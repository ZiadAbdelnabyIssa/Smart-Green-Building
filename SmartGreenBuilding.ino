// Smart Green Building | New Mansoura University
// Reconstructed firmware for an Arduino Uno. Confirm the pin map before use.
// Each externally powered DS18B20 has its own OneWire data pin.
#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Servo.h>

const uint8_t REFERENCE_PIN = 2;
const uint8_t INSULATED_PIN = 4;
const uint8_t FAN_PIN = 7;   // Logic input of an external fan driver
const uint8_t SERVO_PIN = 8;
const bool FAN_ACTIVE_HIGH = true;
const float START_C = 30.0f;
const float STOP_C = 28.0f;
const uint32_t SAMPLE_MS = 1000;
const uint32_t CONVERSION_MS = 800;
const uint32_t MOVE_MS = 15000;
// Example sweep. Check the linkage's travel before connecting it.
const uint8_t ANGLES[] = {10, 40, 70, 40};
const uint8_t ANGLE_COUNT = sizeof(ANGLES) / sizeof(ANGLES[0]);

OneWire referenceBus(REFERENCE_PIN);
OneWire insulatedBus(INSULATED_PIN);
DallasTemperature referenceRoom(&referenceBus);
DallasTemperature insulatedRoom(&insulatedBus);
Servo slats;
bool fanOn = false;
bool converting = false;
uint8_t positionIndex = 0;
uint32_t lastMove = 0;
uint32_t sampleStart = 0;

void setFan(bool on) {
  fanOn = on;
  digitalWrite(FAN_PIN, on == FAN_ACTIVE_HIGH ? HIGH : LOW);
}

bool validRoomReading(float c) {
  // Reject disconnects, NaN and the DS18B20 power-up value for this room demo.
  return c >= -55.0f && c <= 125.0f && c != 85.0f;
}

void controlFan(float c) {
  if (!validRoomReading(c)) setFan(false);  // Demo fault policy
  else if (c >= START_C) setFan(true);
  else if (c <= STOP_C) setFan(false);
  // Between thresholds, retain the previous state.
}

void startSample(uint32_t now) {
  referenceRoom.requestTemperatures();
  insulatedRoom.requestTemperatures();
  sampleStart = now;
  converting = true;
}

void printValue(float value, bool valid) {
  if (valid) Serial.print(value, 2);
  else Serial.print(F("NA"));
  Serial.print(',');
}

void reportSample(uint32_t now, float ref, float insulated) {
  bool refOK = validRoomReading(ref);
  bool insulatedOK = validRoomReading(insulated);
  Serial.print(now / 1000UL);
  Serial.print(',');
  printValue(ref, refOK);
  printValue(insulated, insulatedOK);
  printValue(ref - insulated, refOK && insulatedOK);
  Serial.print(fanOn ? F("ON,") : F("OFF,"));
  Serial.println((int)ANGLES[positionIndex]);
}

void setup() {
  setFan(false);
  pinMode(FAN_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("elapsed_s,reference_C,insulated_C,reference_minus_insulated_C,fan,servo_deg"));
  referenceRoom.begin();
  insulatedRoom.begin();
  referenceRoom.setWaitForConversion(false);
  insulatedRoom.setWaitForConversion(false);
  slats.write(ANGLES[0]);
  slats.attach(SERVO_PIN);
  lastMove = millis();
  startSample(lastMove);
}

void loop() {
  const uint32_t now = millis();
  if (now - lastMove >= MOVE_MS) {
    lastMove = now;
    positionIndex = (positionIndex + 1) % ANGLE_COUNT;
    slats.write(ANGLES[positionIndex]);
  }
  if (converting && now - sampleStart >= CONVERSION_MS) {
    converting = false;
    float ref = referenceRoom.getTempCByIndex(0);
    float insulated = insulatedRoom.getTempCByIndex(0);
    controlFan(insulated);
    reportSample(now, ref, insulated);
  }
  if (!converting && now - sampleStart >= SAMPLE_MS) startSample(now);
}
