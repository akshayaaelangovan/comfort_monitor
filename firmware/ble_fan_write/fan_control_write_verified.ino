/*
  Fan Control WRITE command - CONFIRMED from real snoop log
  -------------------------------------------------------
  This replaces the earlier guessed version. The command below was
  decoded directly from a captured BLE snoop log while the official
  Renesas app toggled its LED/control action - same method used to
  confirm the sensor-read protocol.

  CONFIRMED WRITE FORMAT (8 bytes total, written to dee20):
    [cmd=0x01] [id_low] [id_high] [length_low] [length_high] [seq_low] [seq_high] [value]

    cmd = 0x01           -> "write/set parameter" (vs 0x02 for "read")
    id  = 0x0100 (LE)    -> confirmed to be the LED/control toggle
    length = 1 (LE)      -> payload is a single byte
    seq = 0 (LE)         -> sequence number, 0 worked fine in the log
    value = 0x01 or 0x00 -> ON or OFF

  Example raw bytes captured:
    ON:  01 00 01 01 00 00 00 01
    OFF: 01 00 01 01 00 00 00 00

  No NOTIFY response follows this write - just a normal ATT
  write-acknowledgment, so nothing extra to decode on the response side.

  Function below assumes you already have, from your existing sketch:
  - BLERemoteCharacteristic* pRemoteCharWrite   (dee20)
*/

void setFanRelay(BLERemoteCharacteristic* pRemoteCharWrite, bool on) {
  uint8_t cmd[8];
  cmd[0] = 0x01;              // write/set command
  cmd[1] = 0x00;               // id low byte  (id = 0x0100)
  cmd[2] = 0x01;               // id high byte
  cmd[3] = 0x01;               // length low byte (length = 1)
  cmd[4] = 0x00;               // length high byte
  cmd[5] = 0x00;               // seq low byte
  cmd[6] = 0x00;               // seq high byte
  cmd[7] = on ? 0x01 : 0x00;   // the actual ON/OFF value

  pRemoteCharWrite->writeValue(cmd, sizeof(cmd), true); // true = write with response

  Serial.printf("Sent fan control WRITE: %s\n", on ? "ON" : "OFF");
}

/*
  Example usage once merged into your main sketch:

    setFanRelay(pRemoteCharWrite, true);   // turn fan/LED ON
    delay(2000);
    setFanRelay(pRemoteCharWrite, false);  // turn fan/LED OFF

  This is now CONFIRMED correct from a real captured log, not a guess -
  same confidence level as the sensor-read protocol.
*/
