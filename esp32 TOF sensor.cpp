#include <Wire.h>
#include <Adafruit_VL53L0X.h>

Adafruit_VL53L0X sensor;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  if (!sensor.begin()) {
    Serial.println("Sensor not found!");
    while (1) delay(10);
  }

  Serial.println("Sensor ready!");
}

void loop() {
  VL53L0X_RangingMeasurementData_t measure;
  sensor.rangingTest(&measure, false);

  if (measure.RangeStatus == 0) {
    Serial.print("Distance: ");
    Serial.print(measure.RangeMilliMeter);
    Serial.println(" mm");
  }

  delay(500);
}