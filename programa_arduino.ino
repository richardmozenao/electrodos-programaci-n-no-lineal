const float R_REF = 680.0;
const int SENSOR_PIN = A0;
const int READINGS_PER_SECOND = 100;

void setup() {
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {
    int secondsToLog = Serial.parseInt();
    if (secondsToLog <= 0) {
      while(Serial.available()) Serial.read();
      return;
    }

    for (int i = 0; i < secondsToLog; i++) {
      long sumSensorValue = 0;
      for (int j = 0; j < READINGS_PER_SECOND; j++) {
        sumSensorValue += analogRead(SENSOR_PIN);
        delayMicroseconds(1000000 / READINGS_PER_SECOND - 50);
      }
      float avgSensorValue = (float)sumSensorValue / READINGS_PER_SECOND;
      float voltage = avgSensorValue * (5.0 / 1023.0);

      float unknownResistance;
      if (voltage < 0.01) {
        unknownResistance = 1e9;
      } else if (voltage > 4.99) {
        unknownResistance = 0.0;
      } else {
        unknownResistance = (R_REF * (5.0 - voltage)) / voltage;
      }
      Serial.println(unknownResistance);
    }
    while(Serial.available()) Serial.read();
  }
}