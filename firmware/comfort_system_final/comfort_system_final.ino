/*
  Auto-Remediating Comfort/Mold System - FINAL MERGED SKETCH
  -----------------------------------------------------------
  Combines everything confirmed working:
    1. Real BLE sensor read protocol (RA6E2 -> ESP32) - confirmed on real hardware
    2. Sustained-condition + hysteresis logic - confirmed on real hardware
    3. Local relay control (ESP32 GPIO -> physical relay -> fan) - confirmed working
    4. RA6E2-side fan/LED control write command - confirmed from real snoop log

  This sketch reads live temperature/humidity from the RA6E2 over BLE,
  applies the sustained-condition check, and drives BOTH:
    - the physical relay wired to the ESP32 (controls the actual fan)
    - the RA6E2's own control output (id 0x0100), kept in sync as a bonus

  Requires: NimBLE-Arduino library

  BEFORE REAL DEPLOYMENT:
    Change SUSTAIN_DURATION_MS from the 15-second TEST value to a real
    value - 600000UL (10 min) or 900000UL (15 min) - see line below.
*/

#include <NimBLEDevice.h>

// ---------- BLE CONFIG (confirmed working) ----------
static const char* TARGET_ADDRESS   = "48:23:35:58:58:fa";
static const char* SERVICE_UUID     = "18424398-7cbc-11e9-8f9e-2a86e4085a59";
static const char* WRITE_CHAR_UUID  = "2d86686a-53dc-25b3-0c4a-f0e10c8dee20";
static const char* SENSOR_CHAR_UUID = "2d86686a-53dc-25b3-0c4a-f0e10c8dee22";

static const uint16_t PARAM_ID_TEMPERATURE = 0x0201;
static const uint16_t PARAM_ID_HUMIDITY    = 0x0202;
static const uint16_t PARAM_ID_FAN_CONTROL = 0x0100; // confirmed from snoop log

NimBLEClient* pClient = nullptr;
NimBLERemoteCharacteristic* pWriteChar = nullptr;
NimBLERemoteCharacteristic* pSensorChar = nullptr;

volatile float latestTemperature = NAN;
volatile float latestHumidity = NAN;
volatile bool newTemperature = false;
volatile bool newHumidity = false;

// ---------- LOCAL RELAY CONFIG (confirmed working) ----------
const int RELAY_PIN = 26;

// ---------- HYSTERESIS / SUSTAIN CONFIG (confirmed working) ----------
const float TEMP_THRESHOLD = 28.0;      // Celsius
const float HUMIDITY_THRESHOLD = 60.0;  // percent

// *** TEST VALUE - CHANGE BEFORE REAL DEPLOYMENT ***
const unsigned long SUSTAIN_DURATION_MS = 15000; // 15 sec for testing
// Real deployment: change to 600000UL (10 min) or 900000UL (15 min)

bool fanOn = false;
bool conditionIsRisky = false;
unsigned long riskyStateStartTime = 0;
bool trackingRisky = false;

bool haveTemp = false;
bool haveHumidity = false;

// ---------- RELAY CONTROL (confirmed working) ----------
void setRelay(bool on) {
  // Active LOW relay: LOW = ON, HIGH = OFF
  digitalWrite(RELAY_PIN, on ? LOW : HIGH);
}

// ---------- RA6E2-SIDE FAN CONTROL WRITE (confirmed from snoop log) ----------
void setFanRelayOnBoard(bool on) {
  if (pWriteChar == nullptr) return;

  uint8_t cmd[8];
  cmd[0] = 0x01;              // write/set command
  cmd[1] = 0x00;              // id low byte  (id = 0x0100)
  cmd[2] = 0x01;              // id high byte
  cmd[3] = 0x01;              // length low byte (length = 1)
  cmd[4] = 0x00;              // length high byte
  cmd[5] = 0x00;              // seq low byte
  cmd[6] = 0x00;              // seq high byte
  cmd[7] = on ? 0x01 : 0x00;  // the actual ON/OFF value

  pWriteChar->writeValue(cmd, sizeof(cmd), true);
  Serial.printf("RA6E2-side control WRITE sent: %s\n", on ? "ON" : "OFF");
}

// ---------- BLE SENSOR READ (confirmed working) ----------
void requestParameter(uint16_t paramId) {
    uint8_t cmd[3];
    cmd[0] = 0x02;
    cmd[1] = paramId & 0xFF;
    cmd[2] = (paramId >> 8) & 0xFF;
    pWriteChar->writeValue(cmd, 3, true);
}

void notifyCallback(NimBLERemoteCharacteristic* pChar, uint8_t* pData, size_t length, bool isNotify) {
    if (length < 8) return;

    uint16_t idEcho  = pData[2] | (pData[3] << 8);
    uint16_t dataLen = pData[4] | (pData[5] << 8);

    if (dataLen == 4 && length >= 8 + 4) {
        float value;
        memcpy(&value, pData + 8, 4);

        if (idEcho == PARAM_ID_TEMPERATURE) {
            latestTemperature = value;
            newTemperature = true;
        } else if (idEcho == PARAM_ID_HUMIDITY) {
            latestHumidity = value;
            newHumidity = true;
        }
    }
}

bool connectToBoard() {
    Serial.print("Connecting to ");
    Serial.println(TARGET_ADDRESS);

    NimBLEAddress targetAddrPublic(TARGET_ADDRESS, BLE_ADDR_PUBLIC);
    bool connected = pClient->connect(targetAddrPublic);

    if (!connected) {
        NimBLEAddress targetAddrRandom(TARGET_ADDRESS, BLE_ADDR_RANDOM);
        connected = pClient->connect(targetAddrRandom);
    }

    if (!connected) {
        Serial.println("Connection failed.");
        return false;
    }

    Serial.println("Connected!");

    NimBLERemoteService* pService = pClient->getService(SERVICE_UUID);
    if (pService == nullptr) {
        Serial.println("Could not find the custom service.");
        return false;
    }

    pWriteChar = pService->getCharacteristic(WRITE_CHAR_UUID);
    pSensorChar = pService->getCharacteristic(SENSOR_CHAR_UUID);

    if (pWriteChar == nullptr || pSensorChar == nullptr) {
        Serial.println("Could not find required characteristics.");
        return false;
    }

    bool subscribed = pSensorChar->subscribe(true, notifyCallback);
    if (!subscribed) {
        Serial.println("Failed to subscribe to notifications.");
        return false;
    }

    Serial.println("Subscribed. Ready to request sensor values.");
    return true;
}

// ---------- SUSTAINED-CONDITION + HYSTERESIS EVALUATION (confirmed working) ----------
void evaluateFanLogic(float temp, float humidity) {
  bool nowRisky = (temp >= TEMP_THRESHOLD) && (humidity >= HUMIDITY_THRESHOLD);

  if (nowRisky != conditionIsRisky) {
    conditionIsRisky = nowRisky;
    trackingRisky = nowRisky;
    riskyStateStartTime = millis();
    Serial.printf(">> Condition just flipped to %s. Starting sustain timer.\n",
                  nowRisky ? "RISKY" : "SAFE");
  }

  unsigned long elapsed = millis() - riskyStateStartTime;

  if (trackingRisky && !fanOn && elapsed >= SUSTAIN_DURATION_MS) {
    fanOn = true;
    setRelay(true);           // physical relay -> real fan
    setFanRelayOnBoard(true); // keep RA6E2's own control output in sync
    Serial.println(">>> SUSTAINED RISKY CONDITIONS MET. TURNING FAN ON. <<<");
  } else if (!trackingRisky && fanOn && elapsed >= SUSTAIN_DURATION_MS) {
    fanOn = false;
    setRelay(false);
    setFanRelayOnBoard(false);
    Serial.println(">>> SUSTAINED SAFE CONDITIONS MET. TURNING FAN OFF. <<<");
  }

  Serial.printf("Temp: %.2fC  Humidity: %.2f%%  -> %s | FAN: %s\n",
                temp, humidity, nowRisky ? "RISKY" : "SAFE", fanOn ? "ON" : "OFF");
}

void setup() {
    Serial.begin(115200);
    delay(2000);
    Serial.println("Starting Auto-Remediating Comfort/Mold System...");

    pinMode(RELAY_PIN, OUTPUT);
    setRelay(false); // start OFF

    NimBLEDevice::init("ESP32-ComfortSystem");
    pClient = NimBLEDevice::createClient();

    connectToBoard();
}

unsigned long lastRequest = 0;

void loop() {
    if (pClient == nullptr || !pClient->isConnected()) {
        Serial.println("Not connected. Reconnecting...");
        delay(1500);
        connectToBoard();
        return;
    }

    // Request temperature and humidity every 3 seconds.
    if (millis() - lastRequest > 3000) {
        lastRequest = millis();
        requestParameter(PARAM_ID_TEMPERATURE);
        delay(150);
        requestParameter(PARAM_ID_HUMIDITY);
    }

    if (newTemperature) {
        newTemperature = false;
        latestTemperature = latestTemperature; // already updated in callback
        haveTemp = true;
    }
    if (newHumidity) {
        newHumidity = false;
        haveHumidity = true;
    }

    // Only evaluate once we have at least one of each reading.
    if (haveTemp && haveHumidity) {
        evaluateFanLogic(latestTemperature, latestHumidity);
    }

    delay(20);
}
