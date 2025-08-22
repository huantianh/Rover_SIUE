void printdata(void)
{
  if (PRINT_VOLS == '1')
  {
    Serial.println(voltage_sen);
  }

  if (PRINT_CURS == '1')
  {
    Serial.println(current_sen);
  }


  if (PRINT_SPEED_PID == '1')
  {
    Serial.print(micros() * 0.000001);
    Serial.print("  ,  ");
    Serial.print(rpm_setpoint[0]);
    Serial.print("  ,  ");
    Serial.print(rpm_setpoint[1]);
    Serial.print("  ,  ");
    Serial.print(rpmValues[0]);
    Serial.print("  ,  ");
    Serial.println(rpmValues[1]);
  }
}
