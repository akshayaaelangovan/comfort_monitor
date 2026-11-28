/*
  ESP32 BLE Sensor Reader - USING THE REAL RA6E2 PROTOCOL
  -----------------------------------------------------------
  Decoded directly from a Bluetooth HCI snoop log of the official
  Renesas QuickConnect companion app successfully reading sensor data.

  THE REAL PROTOCOL (not plain GATT read/write):
    1. Subscribe to NOTIFY on dee22 (CCCD write, handled automatically
       by NimBLE's subscribe() call)
    2. To request a value, WRITE 3 bytes to dee20:
         [0x02] [id_low_byte] [id_high_byte]
       where the ID is little-endian and matches the RA6E2's internal
       parameter table:
         0x0201 = TEMPERATURE  -> write bytes: 02 01 02
         0x0202 = HUMIDITY     -> write bytes: 02 02 02
    3. The answer comes back via a NOTIFY on dee22, NOT a direct read
       response. Each notification has an 8-byte header:
         [cmd_echo:2 LE] [id_echo:2 LE] [length:2 LE] [seq:2 LE] [payload]
       For temperature/humidity, length is always 4 and the payload is
       a little-endian 32-bit float (IEEE 754).

  This matches values confirmed directly from the snoop log, e.g.
  temperature 29.65, humidity 48.01 - sane, real readings.

  Requires: NimBLE-Arduino library
*/

#include <NimBLEDevice.h>

static const char* TARGET_ADDRESS   = "48:23:35:58:58:fa";
static const char* SERVICE_UUID     = "18424398-7cbc-11e9-8f9e-2a86e4085a59";
static const char* WRITE_CHAR_UUID  = "2d86686a-53dc-25b3-0c4a-f0e10c8dee20";
static const char* SENSOR_CHAR_UUID = "2d86686a-53dc-25b3-0c4a-f0e10c8dee22";

// Parameter IDs taken directly from the RA6E2's own GUI schema (id 0x0000
// response), confirmed working in the snoop log.
static const uint16_t PARAM_ID_TEMPERATURE = 0x0201;
static const uint16_t PARAM_ID_HUMIDITY    = 0x0202;

NimBLEClient* pClient = nullptr;
NimBLERemoteCharacteristic* pWriteChar = nullptr;
NimBLERemoteCharacteristic* pSensorChar = nullptr;

// Latest values, updated whenever a notification with matching ID arrives.
volatile float latestTemperature = NAN;
volatile float latestHumidity = NAN;
volatile bool newTemperature = false;
volatile bool newHumidity = false;

void requestParameter(uint16_t paramId) {
    uint8_t cmd[3];
    cmd[0] = 0x02;                       // "read parameter" command
    cmd[1] = paramId & 0xFF;             // ID low byte
    cmd[2] = (paramId >> 8) & 0xFF;      // ID high byte
    pWriteChar->writeValue(cmd, 3, true); // true = with response (matches app's Write Req)
}

void notifyCallback(NimBLERemoteCharacteristic* pChar, uint8_t* pData, size_t length, bool isNotify) {
    if (length < 8) return; // too short to contain our header

    uint16_t idEcho  = pData[2] | (pData[3] << 8);
    uint16_t dataLen = pData[4] | (pData[5] << 8);

    if (dataLen == 4 && length >= 8 + 4) {
        float value;
        memcpy(&value, pData + 8, 4); // little-endian float, matches ESP32's native layout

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

    // CRITICAL: must subscribe to notify BEFORE writing any request,
    // exactly like the working app does.
    bool subscribed = pSensorChar->subscribe(true, notifyCallback);
    if (!subscribed) {
        Serial.println("Failed to subscribe to notifications.");
        return false;
    }

    Serial.println("Subscribed. Ready to request sensor values.");
    return true;
}

void setup() {
    Serial.begin(115200);
    delay(2000);
    Serial.println("Starting BLE sensor reader (real protocol)...");

    NimBLEDevice::init("ESP32-SensorReal");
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
        delay(150); // brief gap between requests, matches app's pacing
        requestParameter(PARAM_ID_HUMIDITY);
    }

    if (newTemperature) {
        newTemperature = false;
        Serial.printf("Temperature: %.2f C\n", latestTemperature);
    }
    if (newHumidity) {
        newHumidity = false;
        Serial.printf("Humidity: %.2f %%\n", latestHumidity);
    }

    delay(20);
}
