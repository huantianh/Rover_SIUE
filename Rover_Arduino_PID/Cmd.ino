/*******************************              GIVING COMMAND                *******************************************/
void parseCommand()
{
  char command = rcv_buffer[0]; // our first byte tells us the command char is equivalent to byte
  switch (command)
  {


    ////////////////////////////////////////////////////////////////             Move Robot Forward
    case 'f':
    case 'F':

      int pwm;
      sscanf(&rcv_buffer[1], " %d \r", &pwm);
      roboclaw.ForwardM1(address, pwm);
      roboclaw.ForwardM2(address, pwm);
      break;

    /////////////////////////////////////////////////////////////////            Move Robot Backward
    case 'b':
    case 'B':

      int pwm1;
      sscanf(&rcv_buffer[1], " %d \r", &pwm1);
      roboclaw.BackwardM1(address, pwm1);
      roboclaw.BackwardM2(address, pwm1);
      break;

    /////////////////////////////////////////////////////////////////            Right
    case 'r':
    case 'R':

      int pwm2;
      sscanf(&rcv_buffer[1], " %d \r", &pwm2);
      roboclaw.ForwardM1(address, pwm2);
      roboclaw.BackwardM2(address, pwm2);
      break;

    /////////////////////////////////////////////////////////////////            Left
    case 'l':
    case 'L':

      int pwm3;
      sscanf(&rcv_buffer[1], " %d \r", &pwm3);
      roboclaw.ForwardM2(address, pwm3);
      roboclaw.BackwardM1(address, pwm3);
      break;


    ////////////////////////////////////////////////////////////////             Voltage Sensor
    case 't':
    case 'T':

      VOLSSwitch                            = '1';
      CURSSwitch                            = '0';
      //      printSwitch                           = '1';

      PRINT_VOLS                            = '1';
      PRINT_CURS                            = '0';
      PRINT_SPEED_PID                       = '0';

      break;

    ////////////////////////////////////////////////////////////////             Current Sensor
    case 'o':
    case 'O':

      VOLSSwitch                            = '0';
      CURSSwitch                            = '1';
      //      printSwitch                           = '1';

      PRINT_VOLS                            = '0';
      PRINT_CURS                            = '1';
      PRINT_SPEED_PID                       = '0';
      break;

    ////////////////////////////////////////////////////////////////              MOTOR RPM
    case 'v':
    case 'V':

      int rpm0;
      int rpm1;
      sscanf(&rcv_buffer[1], "%d %d \r", &rpm0, &rpm1);
      rpm_setpoint[0] = rpm0;
      rpm_setpoint[1] = rpm1;

      pidSwitch                             = '1';
      for (int i = 0; i < 2; i++)
      {
        if (rpm_setpoint[i] < 0)
        {
          speed_pid_backward_switch = 1;
          speed_pid_forward_switch = 0;
        }
        if (rpm_setpoint[i] > 0)
        {
          speed_pid_backward_switch = 0;
          speed_pid_forward_switch = 1;
        }
      }

      PRINT_VOLS                            = '0';
      PRINT_CURS                            = '0';
      PRINT_SPEED_PID                       = '1';

    ////////////////////////////////////////////////////////////////             PRINT DATA
    case 'p':
    case 'P':

      printSwitch                           = '1';
      break;

    ////////////////////////////////////////////////////////////////            STOP
    case 's':
    case 'S':

      printSwitch                           = '0';
      VOLSSwitch                            = '0';
      CURSSwitch                            = '0';
      pidSwitch                             = '0';

      roboclaw.BackwardM1(address, 0);
      roboclaw.BackwardM2(address, 0);
      break;
  }
}
