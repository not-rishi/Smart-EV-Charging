#include <Wire.h>
#include <Adafruit_INA219.h>

#define IR_SENSOR 2
#define RED_LED 10
#define GREEN_LED 9

Adafruit_INA219 ina219;
bool inaAvailable = false;

void setup() {
  Serial.begin(9600);

  pinMode(IR_SENSOR, INPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  Wire.begin();

  if (ina219.begin()) {
    inaAvailable = true;
  }
}

void loop() {
  // IR sensor always works independently
  bool occupied = (digitalRead(IR_SENSOR) == LOW);

  digitalWrite(RED_LED, occupied ? HIGH : LOW);
  digitalWrite(GREEN_LED, occupied ? LOW : HIGH);

  float voltage = 0;
  float current = 0;
  float power = 0;

  // Read INA219 only if available
  if (inaAvailable) {
    voltage = ina219.getBusVoltage_V();
    current = ina219.getCurrent_mA();
    power = ina219.getPower_mW();
  }

  // Send JSON to Python
  Serial.print("{");

  Serial.print("\"occupied\":");
  Serial.print(occupied ? "true" : "false");

  Serial.print(",\"ina_available\":");
  Serial.print(inaAvailable ? "true" : "false");

  Serial.print(",\"voltage\":");
  Serial.print(voltage, 2);

  Serial.print(",\"current\":");
  Serial.print(current, 2);

  Serial.print(",\"power\":");
  Serial.print(power, 2);

  Serial.println("}");

  delay(1000);
}
