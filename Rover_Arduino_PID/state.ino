/*************************************************    Update RPM    ***********************************************/
double pastEncoderValues[2]   = {0, 0};
unsigned long pastTimes[2]    = {0, 0};// millis() works for up to 50days! we'll need an unsigned long for it
double changeInEncoders[2]    = {0, 0};
double changeInRevolutions[2] = {0, 0};
double changeInTimeSeconds[2] = {0, 0};

void updateRPM()
{
  for ( int i = 0; i < 2; i++)
  {
    changeInEncoders[i] = encoderCounts[i] - pastEncoderValues[i];
    changeInTimeSeconds[i] = ((micros() - pastTimes[i]) * 0.000001); // *.001 to convert to seconds
    changeInRevolutions[i] = changeInEncoders[i] / 500;

    rpmValues[i] = (changeInRevolutions[i] / (changeInTimeSeconds[i])) * 60; // *60 to get Revolutions per MINUTE

    // update our values to be used next time around
    pastTimes[i] = micros();
    pastEncoderValues[i] = encoderCounts[i];
  }
}
/***************************************************************************************************************************************/
