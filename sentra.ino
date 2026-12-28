
#include "AdafruitIO_WiFi.h"
#include <math.h>

// ========== WiFi ==========
#define WIFI_SSID       "YOUR_WIFI_NAME"
#define WIFI_PASS       "YOUR_WIFI_PASSWORD"

// ========== Adafruit IO ==========
#define IO_USERNAME     "YOUR_ADAFRUIT_USERNAME"
#define IO_KEY          "YOUR_ADAFRUIT_KEY"

AdafruitIO_WiFi io(IO_USERNAME, IO_KEY, WIFI_SSID, WIFI_PASS);

// ========== Adafruit IO Feeds ==========
AdafruitIO_Feed *skinFeed = io.feed("skin-temp");
AdafruitIO_Feed *environmentFeed = io.feed("environment-temp");
AdafruitIO_Feed *movementFeed = io.feed("movement");
AdafruitIO_Feed *fallFeed = io.feed("fall");

// ========== ESP32 Pins ==========
#define SKIN_LM35_PIN 39
#define ENV_LM35_PIN  36

#define AX_PIN 35
#define AY_PIN 32
#define AZ_PIN 33

#define MOTOR_PIN 21

// ========== Settings ==========
const float AMBIENT_LIMIT = 35.0;
const float SKIN_LIMIT = 37.0;

const float FALL_LIMIT = 2.5;

bool FALL = false;
bool dangerous = false;

unsigned long lastUpload = 0;
unsigned long lastMotor = 0;
unsigned long motorStart = 0;

const unsigned long UPLOAD_INTERVAL = 30000;
const unsigned long MOTOR_DURATION = 1500;
const unsigned long MOTOR_COOLDOWN = 5000;

// ========== ADXL335 Calibration ==========
float zeroX = 1.65;
float zeroY = 1.65;
float zeroZ = 1.65;

// ========== Setup ==========
void setup() {
  Serial.begin(115200);

  pinMode(MOTOR_PIN, OUTPUT);
  digitalWrite(MOTOR_PIN, LOW);

  analogReadResolution(12);

  analogSetPinAttenuation(SKIN_LM35_PIN, ADC_11db);
  analogSetPinAttenuation(ENV_LM35_PIN, ADC_11db);

  analogSetPinAttenuation(AX_PIN, ADC_11db);
  analogSetPinAttenuation(AY_PIN, ADC_11db);
  analogSetPinAttenuation(AZ_PIN, ADC_11db);

  Serial.println("SENTRA Starting...");

  io.connect();

  while (io.status() < AIO_CONNECTED) {
    Serial.print(".");
    io.run();
    delay(500);
  }

  Serial.println();
  Serial.println("Adafruit IO Connected!");
}

// ========== LM35 Temperature ==========
float readLM35(int pin) {
  int milliVolts = analogReadMilliVolts(pin);
  return milliVolts / 10.0;
}

// ========== ADXL335 Accelerometer ==========
void readAccelerometer(float &x, float &y, float &z) {

  float vx = analogReadMilliVolts(AX_PIN) / 1000.0;
  float vy = analogReadMilliVolts(AY_PIN) / 1000.0;
  float vz = analogReadMilliVolts(AZ_PIN) / 1000.0;

  x = (vx - zeroX) / 0.300;
  y = (vy - zeroY) / 0.300;
  z = (vz - zeroZ) / 0.300;
}

// ========== Vibration Motor Control ==========
void controlMotor() {

  unsigned long now = millis();

  if (dangerous && now - lastMotor >= MOTOR_COOLDOWN) {
    digitalWrite(MOTOR_PIN, HIGH);

    motorStart = now;
    lastMotor = now;
  }

  if (digitalRead(MOTOR_PIN) == HIGH &&
      now - motorStart >= MOTOR_DURATION) {

    digitalWrite(MOTOR_PIN, LOW);
  }
}

// ========== Main Loop ==========
void loop() {

  io.run();

  // Read temperatures
  float skinTemp = readLM35(SKIN_LM35_PIN);
  float environmentTemp = readLM35(ENV_LM35_PIN);

  // Read accelerometer
  float ax, ay, az;

  readAccelerometer(ax, ay, az);

  float acceleration = sqrt(
    ax * ax +
    ay * ay +
    az * az
  );

  // Detect unusual acceleration event
  FALL = (acceleration >= FALL_LIMIT);

  // Heat-related warning conditions
  dangerous =
    (environmentTemp >= AMBIENT_LIMIT &&
     skinTemp >= SKIN_LIMIT);

  // Include movement event in alert
  if (FALL) {
    dangerous = true;
  }

  // Control vibration motor
  controlMotor();

  // Serial Monitor
  Serial.println("----------------------");

  Serial.print("Skin Temperature: ");
  Serial.println(skinTemp);

  Serial.print("Environment Temperature: ");
  Serial.println(environmentTemp);

  Serial.print("Acceleration: ");
  Serial.println(acceleration);

  Serial.print("FALL: ");
  Serial.println(FALL);

  Serial.print("Dangerous: ");
  Serial.println(dangerous);

  // Upload data every 30 seconds
  if (millis() - lastUpload >= UPLOAD_INTERVAL) {

    lastUpload = millis();

    skinFeed->save(skinTemp);
    environmentFeed->save(environmentTemp);
    movementFeed->save(acceleration);
    fallFeed->save(FALL ? 1 : 0);

    Serial.println("Data sent to Adafruit IO");
  }

  delay(500);
}
