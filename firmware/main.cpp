#include <SparkFun_TB6612.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <WiFi.h>
#include <ArduinoOTA.h>

const char *Apssid = "NottyBots";
const char *Appassword = "12345678";

unsigned long lastCommandTime = 0;
const unsigned long COMMAND_TIMEOUT = 2000;

Adafruit_MPU6050 mpu;

// PINOUT - Motor Drivers
#define ENA 14
#define INA 26
#define INB 27
#define ENB 32
#define INC 25
#define IND 33
#define ENC 2    // unused but defined for reference
#define INE 18   // unused but defined for reference
#define INF 4    // unused but defined for reference
#define END 13
#define ING 19
#define INH 23

int motorMaxPWM = 70;
int turnPWM = 70;

#define batVoltagePin 36
float batVoltage = 0;

#define RXD2 16
#define TXD2 17

float yawAngle = 0;
float gyroZOffsetDeg = 0;

const int offsetA = -1;
const int offsetB = -1;
const int offsetD = 1;

Motor motorLeft = Motor(INA, INB, ENA, offsetA, NULL);
Motor motorRight = Motor(INC, IND, ENB, offsetB, NULL);
Motor collectionPlatform = Motor(ING, INH, END, offsetD, NULL);

void MPU_Setup();
void wifiSetup();
float readGyroZDegPerSec();
void calibrateYawGyro();
void clearPiSerialBuffer();
void turnLeft90();
void turnRight90();
void turn180();

void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2);
  wifiSetup();
  MPU_Setup();
  calibrateYawGyro();
  Serial.println("ESP32 Ready");
  Serial.println("Waiting for Raspberry Pi command...");
}

String currentCommand = "NONE";
String command = "NONE";

void loop() {
  ArduinoOTA.handle();

  bool commandFresh = (millis() - lastCommandTime) < COMMAND_TIMEOUT;

  if (!commandFresh) {
    currentCommand = "STOP";
    brake(motorLeft, motorRight);
    collectionPlatform.brake();
    // Don't return — still read battery below
  }

  if (Serial2.available()) {
    command = Serial2.readStringUntil('\n');
    command.trim();
    Serial.print("Received from Pi: ");
    Serial.println(command);
    lastCommandTime = millis();
    if (command != "PING") {
      currentCommand = command;
    }
  }

  if (!commandFresh) {
    // Already braked above, skip action processing
  } else if (currentCommand == "FORWARD") {
    Serial.println("Action: Move Forward");
    forward(motorLeft, motorRight, motorMaxPWM);

  } else if (currentCommand == "LEFT") {
    Serial.println("Action: Turn Left");
    left(motorLeft, motorRight, turnPWM);

  } else if (currentCommand == "RIGHT") {
    Serial.println("Action: Turn Right");
    right(motorLeft, motorRight, turnPWM);

  } else if (currentCommand == "LEFT90") {
    Serial.println("Action: Turn Left 90");
    turnLeft90();

  } else if (currentCommand == "RIGHT90") {
    Serial.println("Action: Turn Right 90");
    turnRight90();

  } else if (currentCommand == "TURN180") {
    Serial.println("Action: Turn 180");
    turn180();

  } else if (currentCommand == "BACK") {
    Serial.println("Action: Move Backward");
    back(motorLeft, motorRight, motorMaxPWM);

  } else if (currentCommand == "STOP") {
    Serial.println("Action: Stop");
    brake(motorLeft, motorRight);

  } else if (currentCommand == "LIFT") {
    Serial.println("Action: Lifting Balls");
    collectionPlatform.drive(80);

  } else if (currentCommand == "DROP") {
    Serial.println("Action: Dropping Platform");
    collectionPlatform.drive(-80);

  } else if (currentCommand == "END") {
    Serial.println("Action: Done");
    collectionPlatform.brake();
    brake(motorLeft, motorRight);

  } else if (currentCommand.startsWith("PWM ")) {
    // BUG FIX: was using command instead of currentCommand
    int pwmValue = currentCommand.substring(4).toInt();
    pwmValue = constrain(pwmValue, 0, 130);
    motorMaxPWM = pwmValue;
    Serial.print("motorMaxPWM set to: ");
    Serial.println(motorMaxPWM);

  } else if (currentCommand.startsWith("ROT ")) {
    // BUG FIX: was using command instead of currentCommand
    int pwmValue = currentCommand.substring(4).toInt();
    pwmValue = constrain(pwmValue, 0, 130);
    turnPWM = pwmValue;
    Serial.print("turnPWM set to: ");
    Serial.println(turnPWM);

  } else {
    Serial.println("Unknown command");
    brake(motorLeft, motorRight);
  }

  // Battery voltage always read (not skipped on timeout)
  batVoltage = (analogRead(batVoltagePin) / 4095.0) * ((3.233 * 12.6) / (3.233 + 9.9));
  Serial.print("Battery Voltage: ");
  Serial.println(batVoltage);
}

float readGyroZDegPerSec() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  float gyroZDeg = g.gyro.z * 180.0 / PI;
  return gyroZDeg - gyroZOffsetDeg;
}

void calibrateYawGyro() {
  Serial.println("Calibrating yaw gyro. Keep robot still...");
  float sum = 0;
  for (int i = 0; i < 500; i++) {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);
    sum += g.gyro.z * 180.0 / PI;
    delay(5);
  }
  gyroZOffsetDeg = sum / 500.0;
  Serial.print("Yaw gyro offset: ");
  Serial.println(gyroZOffsetDeg);
}

void clearPiSerialBuffer() {
  while (Serial2.available()) {
    Serial2.read();
  }
}

void turnLeft90() {
  yawAngle = 0;
  unsigned long lastTime = millis();
  unsigned long turnStartTime = millis();
  left(motorLeft, motorRight, turnPWM);

  while (abs(yawAngle) < 90 && millis() - turnStartTime < 3000) {
    unsigned long now = millis();
    float dt = (now - lastTime) / 1000.0;
    dt = constrain(dt, 0.0, 0.1); // BUG FIX: clamp dt to prevent runaway integration
    lastTime = now;
    float gyroZ = readGyroZDegPerSec();
    yawAngle += gyroZ * dt;
    Serial.print("Turning LEFT, Yaw angle: ");
    Serial.println(yawAngle);
    delay(5);
  }

  brake(motorLeft, motorRight);
  clearPiSerialBuffer();
  Serial2.println("DONE:TURN90L"); // BUG FIX: notify Pi that turn is complete
  Serial.println("Left turn finished. Waiting for latest Pi command...");
  lastCommandTime = millis(); // BUG FIX: reset timeout so robot doesn't immediately brake
  delay(100);
}

void turnRight90() {
  yawAngle = 0;
  unsigned long lastTime = millis();
  unsigned long turnStartTime = millis();
  right(motorLeft, motorRight, turnPWM);

  while (abs(yawAngle) < 90 && millis() - turnStartTime < 3000) {
    unsigned long now = millis();
    float dt = (now - lastTime) / 1000.0;
    dt = constrain(dt, 0.0, 0.1); // BUG FIX: clamp dt
    lastTime = now;
    float gyroZ = readGyroZDegPerSec();
    yawAngle += gyroZ * dt;
    Serial.print("Turning RIGHT, Yaw angle: ");
    Serial.println(yawAngle);
    delay(5);
  }

  brake(motorLeft, motorRight);
  clearPiSerialBuffer();
  Serial2.println("DONE:TURN90R"); // BUG FIX: notify Pi that turn is complete
  Serial.println("Right turn finished. Waiting for latest Pi command...");
  lastCommandTime = millis(); // BUG FIX: reset timeout
  delay(100);
}

void turn180() {
  yawAngle = 0;
  unsigned long lastTime = millis();
  unsigned long turnStartTime = millis();
  right(motorLeft, motorRight, turnPWM);

  while (abs(yawAngle) < 180 && millis() - turnStartTime < 3000) {
    unsigned long now = millis();
    float dt = (now - lastTime) / 1000.0;
    dt = constrain(dt, 0.0, 0.1); // BUG FIX: clamp dt
    lastTime = now;
    float gyroZ = readGyroZDegPerSec();
    yawAngle += gyroZ * dt;
    Serial.print("Turning 180, Yaw angle: ");
    Serial.println(yawAngle);
    delay(5);
  }

  brake(motorLeft, motorRight);
  clearPiSerialBuffer();
  Serial2.println("DONE:TURN180");
  Serial.println("180 turn finished. Waiting for latest Pi command...");
  lastCommandTime = millis(); // BUG FIX: reset timeout
  delay(100);
}

void MPU_Setup() {
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) { delay(10); }
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  Serial.print("Accelerometer range set to: ");
  switch (mpu.getAccelerometerRange()) {
    case MPU6050_RANGE_2_G:  Serial.println("+-2G");  break;
    case MPU6050_RANGE_4_G:  Serial.println("+-4G");  break;
    case MPU6050_RANGE_8_G:  Serial.println("+-8G");  break;
    case MPU6050_RANGE_16_G: Serial.println("+-16G"); break;
  }

  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  Serial.print("Gyro range set to: ");
  switch (mpu.getGyroRange()) {
    case MPU6050_RANGE_250_DEG:  Serial.println("+- 250 deg/s");  break;
    case MPU6050_RANGE_500_DEG:  Serial.println("+- 500 deg/s");  break;
    case MPU6050_RANGE_1000_DEG: Serial.println("+- 1000 deg/s"); break;
    case MPU6050_RANGE_2000_DEG: Serial.println("+- 2000 deg/s"); break;
  }

  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  Serial.print("Filter bandwidth set to: ");
  switch (mpu.getFilterBandwidth()) {
    case MPU6050_BAND_260_HZ: Serial.println("260 Hz"); break;
    case MPU6050_BAND_184_HZ: Serial.println("184 Hz"); break;
    case MPU6050_BAND_94_HZ:  Serial.println("94 Hz");  break;
    case MPU6050_BAND_44_HZ:  Serial.println("44 Hz");  break;
    case MPU6050_BAND_21_HZ:  Serial.println("21 Hz");  break;
    case MPU6050_BAND_10_HZ:  Serial.println("10 Hz");  break;
    case MPU6050_BAND_5_HZ:   Serial.println("5 Hz");   break;
  }

  Serial.println("");
  delay(100);
}

void wifiSetup() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(Apssid, Appassword);
  Serial.print("IP address: ");
  Serial.println(WiFi.softAPIP());
  ArduinoOTA.begin();
}