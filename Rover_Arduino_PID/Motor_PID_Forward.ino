/*************************************       PID for Speed        ****************************************************************/
unsigned long now1[2]          = {0, 0};
unsigned long lastTime1[2]     = {0, 0};
unsigned long timeChange1[2]   = {0, 0};
double ITerm1[2]               = {0, 0};
double lastInput1[2]           = {0, 0};
double error1[2]               = {0, 0};
double dInput1[2]              = {0, 0};
double pwm_pid1[2]             = {0, 0};
int    rpms1[2]                = {0, 0};
double SampleTime1             = 1000;

double SampleTimeInSec1 = ((double)SampleTime1) / 1000;

double kp1 = 0.001;
double ki1 = 0.003 * SampleTimeInSec;
double kd1 = 0 / SampleTimeInSec;

double Kp1[] = {kp1, kp1};
double Ki1[] = {ki1, ki1};
double Kd1[] = {kd1, kd1};
int rpm_negative1[2] = {0, 0};

void speed_pid_forward()
{
  for (int i = 0; i < 2; i++)
  {
    if (rpm_setpoint[i])
    {
      //updateRPM();
      now1[i] = micros();
      timeChange1[i] = (now1[i] - lastTime1[i]);

      if (timeChange1[i] >= SampleTime1)
      {

        ///////////////////////////////////////////        Error Variables
        error1[i] = rpm_setpoint[i] - rpmValues[i];
        ITerm1[i] += (Ki1[i] * error1[i]);

        if (ITerm1[i] > 127)
        {
          ITerm1[i] = 127;
        }
        if (ITerm1[i] < 0)
        {
          ITerm1[i] = 0;
        }

        dInput1[i] = (rpmValues[i] - lastInput1[i]);

        ////////////////////////////////////////////       PID output
        pwm_pid1[i] = (Kp1[i] * error1[i]) + ITerm1[i] - (Kd1[i] * dInput1[i]);

        if (pwm_pid1[i] > 127)
        {
          pwm_pid1[i] = 127;
        }
        if (pwm_pid1[i] < 0)
        {
          pwm_pid1[i] = 0;
        }

        ///////////////////////////////////////////        Run Motor
        //        Serial.println(pwm_pid1[0]);/
        roboclaw.ForwardM1(address, pwm_pid1[0]);
        roboclaw.ForwardM2(address, pwm_pid1[1]);

        //////////////////////////////////////////         Remember Variables for next time
        lastInput1[i] = rpmValues[i];
        lastTime1[i] = now1[i];

        delay(2);
      }
    }
    //    if (rpm_setpoint[i] == 0)
    //    {
    //      roboclaw.ForwardBackwardM1(address, 64);
    //      roboclaw.ForwardBackwardM2(address, 64);
    //    }
  }
}
/***************************************************************************************************************************************/
