/*
  Thief Detector - simplified control
  - 'w': Start calibration and arm system
  - 's': Disarm and stop alarm
*/

#include <MPU9250_asukiaaa.h>
#include <BluetoothSerial.h>
#include <Wire.h>

// Pins
#ifdef _ESP32_HAL_I2C_H_
  #define SDA_PIN 21
  #define SCL_PIN 22
#endif
const int BUZZER_PIN = 23;
const int LED_PIN    = 27;

// Objects
MPU9250_asukiaaa sensor;
BluetoothSerial SerialBT;

// --- Parameters ---
const float alpha = 0.08f;
const float triggerThreshold = 0.6f;
const float hysteresis = 0.15f;
const unsigned long triggerConfirmTime = 1200;
const unsigned long movementStopDelay = 4000;
const unsigned long calibTime = 3000;

// --- State ---
enum AlarmState { CALIBRATING, ARMED, TRIGGERED, DISARMED };
AlarmState state = DISARMED;

float baselineX = 0, baselineY = 0, baselineZ = 0;
float smoothX = 0, smoothY = 0, smoothZ = 0;

unsigned long calibStart = 0;
unsigned long movementStart = 0;
unsigned long lastMovementTime = 0;
bool movementActive = false;
bool alarmLatched = false;

// Alarm timing
unsigned long alarmToggleTime = 0;
bool alarmBuzzState = false;
const unsigned long alarmOnMs = 150;
const unsigned long alarmOffMs = 150;

// Send message
void sendStatus(const String &s) {
  Serial.println(s);
  SerialBT.println(s);
}

// Start calibration process
void startCalibration() {
  sendStatus("Calibration started: keep device still.");
  calibStart = millis();
  state = CALIBRATING;
  baselineX = baselineY = baselineZ = 0;
}

// Finish calibration → set baseline and arm system
void finishCalibration(float avgX, float avgY, float avgZ) {
  baselineX = avgX;
  baselineY = avgY;
  baselineZ = avgZ;
  state = ARMED;
  sendStatus("Calibration complete. System ARMED.");
}

// Disarm and stop alarm
void disarmSystem() {
  state = DISARMED;
  alarmLatched = false;
  alarmBuzzState = false;
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  sendStatus("System DISARMED");
}

// Update alarm pattern
void updateAlarmSound() {
  if (state == TRIGGERED || alarmLatched) {
    unsigned long now = millis();
    unsigned long interval = alarmBuzzState ? alarmOnMs : alarmOffMs;
    if (now - alarmToggleTime >= interval) {
      alarmToggleTime = now;
      alarmBuzzState = !alarmBuzzState;
      digitalWrite(BUZZER_PIN, alarmBuzzState ? HIGH : LOW);
      digitalWrite(LED_PIN, alarmBuzzState ? HIGH : LOW);
    }
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
  }
}

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_Detector");

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Wire.begin(SDA_PIN, SCL_PIN);
  sensor.setWire(&Wire);
  sensor.beginAccel();
  sensor.beginGyro();

  if (sensor.accelUpdate() == 0) {
    smoothX = sensor.accelX();
    smoothY = sensor.accelY();
    smoothZ = sensor.accelZ();
  }

  disarmSystem();  // start in disarmed state
}

bool checkMovement(float &dx, float &dy, float &dz, float threshold) {
  dx = abs(smoothX - baselineX);
  dy = abs(smoothY - baselineY);
  dz = abs(smoothZ - baselineZ);
  return (dx > threshold) || (dy > threshold) || (dz > threshold);
}

void loop() {
  unsigned long now = millis();

  // Sensor update
  if (sensor.accelUpdate() == 0) {
    float ax = sensor.accelX();
    float ay = sensor.accelY();
    float az = sensor.accelZ();
    smoothX = alpha * ax + (1 - alpha) * smoothX;
    smoothY = alpha * ay + (1 - alpha) * smoothY;
    smoothZ = alpha * az + (1 - alpha) * smoothZ;
  } else {
    delay(10);
    updateAlarmSound();
    return;
  }

  // Handle Bluetooth or Serial input: only 'w' and 's'
  if (SerialBT.available()) {
    char c = SerialBT.read();
    if (c == 'w') startCalibration();
    else if (c == 's') disarmSystem();
  }
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'w') startCalibration();
    else if (c == 's') disarmSystem();
  }

  // Handle calibration logic
  if (state == CALIBRATING) {
    static unsigned long samples = 0;
    static float accXsum = 0, accYsum = 0, accZsum = 0;

    if (samples == 0) {
      accXsum = accYsum = accZsum = 0;
    }

    accXsum += smoothX;
    accYsum += smoothY;
    accZsum += smoothZ;
    samples++;

    // blink LED during calibration
    if ((now / 500) % 2 == 0) digitalWrite(LED_PIN, HIGH);
    else digitalWrite(LED_PIN, LOW);

    if (now - calibStart >= calibTime) {
      float avgX = accXsum / samples;
      float avgY = accYsum / samples;
      float avgZ = accZsum / samples;
      samples = 0;
      finishCalibration(avgX, avgY, avgZ);
    } else {
      return;
    }
  }

  // Main detection logic
  if (state == ARMED) {
    float dx, dy, dz;
    float activeThreshold = movementActive ? (triggerThreshold - hysteresis) : (triggerThreshold);
    bool nowMoving = checkMovement(dx, dy, dz, activeThreshold);

    if (nowMoving) {
      if (!movementActive) {
        movementStart = now;
        movementActive = true;
        sendStatus("Movement detected...");
      }
      lastMovementTime = now;

      if (!alarmLatched && (now - movementStart >= triggerConfirmTime)) {
        state = TRIGGERED;
        alarmLatched = true;
        alarmToggleTime = now;
        alarmBuzzState = true;
        digitalWrite(BUZZER_PIN, HIGH);
        digitalWrite(LED_PIN, HIGH);
        sendStatus("ALARM TRIGGERED!");
      }
    } else {
      movementActive = false;
    }
  }

  if (state == TRIGGERED) {
    alarmLatched = true;
    if (now - lastMovementTime >= movementStopDelay) {
      state = ARMED;
      alarmLatched = false;
      digitalWrite(BUZZER_PIN, LOW);
      digitalWrite(LED_PIN, LOW);
      sendStatus("ALARM auto-reset (no movement)");
    }
  }

  updateAlarmSound();
  delay(25);
}
