#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP085.h>
#include "DHT.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Servo.h>  

// Config
#define DHTPIN    15
#define DHTTYPE DHT22
#define TRIG_PIN   4
#define ECHO_PIN   5
#define SERVO_PIN  18


DHT dht(DHTPIN,DHTTYPE);
Adafruit_BMP085 bmp;
Adafruit_SSD1306 display(128,64,&Wire,-1);
Servo radarServo;

void setup(){
  Serial.begin(115200);
  dht.begin();
  if (!bmp.begin()) {
    Serial.println("Could not find BMP180 sensor!");
    while (1);
  }
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    while (1);
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  radarServo.attach(SERVO_PIN);

  Serial.println("ESP32 Weather Station with Radar Ready...");
}

float measureDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1.0;
  return duration / 58.0;
}

void loop() {
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();
  float pressure = bmp.readPressure() / 100.0;  
  float altitude = bmp.readAltitude();

  float distance = measureDistanceCm();

  Serial.print("Temp: "); Serial.print(temp); Serial.print(" °C | ");
  Serial.print("Hum: "); Serial.print(hum); Serial.print(" % | ");
  Serial.print("Pressure: "); Serial.print(pressure); Serial.print(" hPa | ");
  Serial.print("Alt: "); Serial.print(altitude); Serial.print(" m | ");
  Serial.print("Dist: "); Serial.print(distance); Serial.println(" cm");

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Temp: "); display.print(temp); display.println(" C");
  display.print("Hum : "); display.print(hum); display.println(" %");
  display.print("Press: "); display.print(pressure); display.println(" hPa");
  display.print("Alt : "); display.print(altitude); display.println(" m");
  display.print("Obj : "); display.print(distance); display.println(" cm");
  display.display();

  for (int angle = 0; angle <= 180; angle += 45) {
    radarServo.write(angle);
    delay(300);
    float dist = measureDistanceCm();
    Serial.print("Angle "); Serial.print(angle);
    Serial.print("° -> "); Serial.print(dist); Serial.println(" cm");
  }

  delay(3000);
}