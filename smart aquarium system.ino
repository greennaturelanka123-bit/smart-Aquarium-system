#define BLYNK_TEMPLATE_ID "TMPL6a7NVAFyP"
#define BLYNK_TEMPLATE_NAME "AquariumController"
#define BLYNK_AUTH_TOKEN "B6inJ0DOIIIvrfiBXRk4FKNvTRQXXHSw"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <ESP32Servo.h>

// Wi-Fi credentials
char ssid[] = "Chandila";
char pass[] = "1231231231";

// Pin definitions
#define ONE_WIRE_BUS 2       // DS18B20 sensor pin
#define LED_PIN 4            // External LED
#define MOTOR_PIN 26         // Motor control pin (filter)
#define SERVO_PIN 15         // Servo motor control

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
Servo myServo;
BlynkTimer timer;

// Read and send temperature to Blynk
void sendTemperature() {
  sensors.requestTemperatures();
  float temperature = sensors.getTempCByIndex(0);
  if (temperature != DEVICE_DISCONNECTED_C) {
    Blynk.virtualWrite(V2, temperature);
  } else {
    Serial.println("Failed to read from DS18B20 sensor");
  }
}

// Filter motor ON/OFF control (GPIO 26)
BLYNK_WRITE(V26) {
  digitalWrite(MOTOR_PIN, param.asInt());;
}

// LED control (GPIO 4)
BLYNK_WRITE(V4) {
  digitalWrite(LED_PIN, param.asInt());
}

// Servo motor control
BLYNK_WRITE(V15) {
  int angle = param.asInt();
  myServo.write(angle);
}

// Reboot ESP32 using virtual button V5
BLYNK_WRITE(V5) {
  int reboot = param.asInt();
  if (reboot == 1) {
    Serial.println("Rebooting ESP32...");
    ESP.restart();
  }
}

void setup() {
  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  pinMode(LED_PIN, OUTPUT);
  pinMode(MOTOR_PIN, OUTPUT);
  digitalWrite(MOTOR_PIN, LOW); // Start motor OFF

  sensors.begin();
  myServo.attach(SERVO_PIN);

  timer.setInterval(2000L, sendTemperature); // Update temp every 2s
}

void loop() {
  Blynk.run();
  timer.run();
}