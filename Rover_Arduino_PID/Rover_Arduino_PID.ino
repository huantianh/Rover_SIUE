/******************************** RoboClaw Library ************************************************/
//Includes required to use Roboclaw library
#include <SoftwareSerial.h>
#include "RoboClaw.h"

//See limitations of Arduino SoftwareSerial
SoftwareSerial serial(10, 11);
RoboClaw roboclaw(&serial, 10000);

#define address 0x80

/*******************************    RC parameters   **********************************************/
int Ystick;
int Xstick;
int SwitchA;
int count = 0;

/************************** Voltage Current Sensor Library ****************************************/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int voltage_sensor_pin = A1;
const int current_sensor_pin = A2;
const int avgSamples = 100;

/************************** Encoder and RPM ****************************************/
volatile long encoderCounts[]              = {0, 0};
int    rpmValues[2]                        = {0, 0};
double rpm_setpoint[2]                     = {0, 0};

/************************** Current and Voltage Sensor ****************************************/
float vOUT;
float voltage_sen = 0;
int vol_sensorValue;
int cur_sensorValue = 0;
int current_sen = 0;
float sensitivity = 1.0; //5000mA per 5000mV = 1
float Vref = 0; // Output voltage with no current: 0.0 mV

char rcv_buffer[64];


char VOLSSwitch                            = '0';
char CURSSwitch                            = '0';
char printSwitch                           = '0';
char pidSwitch                             = '0';

/*****************************************        PRINT DATA SETUP        **************************************************************/
char PRINT_VOLS                            = '0';
char PRINT_CURS                            = '0';
char PRINT_SPEED_PID                       = '0';
int speed_pid_forward_switch               =  0 ;
int speed_pid_backward_switch              =  0 ;

void setup() {
  // Open roboclaw serial ports
  roboclaw.begin(38400);
  Serial.begin(115200);
  // RC pin setup
  pinMode(2, INPUT);
  pinMode(3, INPUT);
  pinMode(4, INPUT);
  pinMode(9, OUTPUT);
  // Relay Turn ON
  digitalWrite(9, HIGH);

}

void loop() {
  receiveBytes();
  SwitchA = pulseIn(4, HIGH, 25000);  // SwitchA
  /////////////////////////////////////    Voltage Sensor
  if (VOLSSwitch == '1')
  {
    voltage_sensor();
  }

  /////////////////////////////////////    Current Sensor
  if (CURSSwitch == '1')
  {
    current_sensor();
  }

  /////////////////////////////////////    Printing
  if (printSwitch == '1')
  {
    printdata(); //print data IMU
  }
  /////////////////////////////////////    RC

  if (SwitchA > 1000)
  {
    RCin();
    pidSwitch = '0';
  }
  /////////////////////////////////////    Encoder
  read_encoder1();
  read_encoder2();
  updateRPM();

  /////////////////////////////////////    PID for Speed
  if (pidSwitch == '1')
  {
    if (speed_pid_forward_switch == 1)
    {
      speed_pid_forward();
    }
    if (speed_pid_backward_switch == 1)
    {
      speed_pid_backward();
    }
  }

}
