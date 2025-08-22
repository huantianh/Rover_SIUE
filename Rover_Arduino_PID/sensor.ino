void read_encoder1()
{
  encoderCounts[0] = roboclaw.ReadEncM1(address);
}

void read_encoder2()
{
  encoderCounts[1] = roboclaw.ReadEncM2(address);
}

/******************************** Current Sensor ************************************************/
void current_sensor()
{
  for (int i = 0; i < avgSamples; i++) {
    cur_sensorValue += analogRead(current_sensor_pin);
    delay(2);
  }
  cur_sensorValue = cur_sensorValue / avgSamples;
  current_sen = ((4.955 * cur_sensorValue) + 10.0) * sensitivity;
}

/******************************** Voltage Sensor ************************************************/
void voltage_sensor()
{
  vol_sensorValue = analogRead(voltage_sensor_pin);
  vOUT = (vol_sensorValue * 5) / 1024.0; // map to ADC resolution
  voltage_sen = vOUT / (7500.0 / (30000.0 + 7500.0)); // voltage division
}
