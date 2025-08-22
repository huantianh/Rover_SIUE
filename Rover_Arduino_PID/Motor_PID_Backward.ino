/*************************************       PID for Speed        ****************************************************************/
unsigned long now[2]          = {0, 0};
unsigned long lastTime[2]     = {0, 0};
unsigned long timeChange[2]   = {0, 0};
double ITerm[2]               = {0, 0};
double lastInput[2]           = {0, 0};
double error[2]               = {0, 0};
double dInput[2]              = {0, 0};
double pwm_pid[2]             = {0, 0};
int    rpms[2]                = {0, 0};
double SampleTime             = 1000;

double SampleTimeInSec = ((double)SampleTime) / 1000;

double kp = 0.001;
double ki = 0.003 * SampleTimeInSec;
double kd = 0 / SampleTimeInSec;

//double kp = 0.3;
//double ki = 0.02;
//double kd = 0;

double Kp[] = {kp, kp};
double Ki[] = {ki, ki};
double Kd[] = {kd, kd};
int rpm_negative[2] = {0, 0};

void speed_pid_backward()
{
  for (int i = 0; i < 2; i++)
  {
    if (rpm_setpoint[i])
    {
      //updateRPM();
      now[i] = micros();
      timeChange[i] = (now[i] - lastTime[i]);

      if (timeChange[i] >= SampleTime)
      {

        ///////////////////////////////////////////        Error Variables
        error[i] = abs(rpm_setpoint[i]) - abs(rpmValues[i]);
        ITerm[i] += (Ki[i] * error[i]);

        if (ITerm[i] > 127)
        {
          ITerm[i] = 127;
        }
        if (ITerm[i] < 0)
        {
          ITerm[i] = 0;
        }

        dInput[i] = (rpmValues[i] - lastInput[i]);

        ////////////////////////////////////////////       PID output
        pwm_pid[i] = (Kp[i] * error[i]) + ITerm[i] - (Kd[i] * dInput[i]);

        if (pwm_pid[i] > 127)
        {
          pwm_pid[i] = 127;
        }
        if (pwm_pid[i] < 0)
        {
          pwm_pid[i] = 0;
        }

        ///////////////////////////////////////////        Run Motor
        //        Serial.println(pwm_pid[0])/;
        roboclaw.BackwardM1(address, pwm_pid[0]);
        roboclaw.BackwardM2(address, pwm_pid[1]);

        //////////////////////////////////////////         Remember Variables for next time
        lastInput[i] = rpmValues[i];
        lastTime[i] = now[i];

        delay(2);
      }
    }
  }
}
/***************************************************************************************************************************************/
