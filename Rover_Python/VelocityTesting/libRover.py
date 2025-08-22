import serial
import math
import time
import numpy as np

# Serial setup, this lets you plug the arduino into any USB port on the raspi
i = 0
portname = '/dev/ttyACM'
while True:
    try:
        ser = serial.Serial(portname + str(i), 115200, timeout=1)
        ser.flushInput()
        ser.flushOutput()
        break
    except:
        i += 1
#wait for serial connection to be established
time.sleep(1)

#clear buffers just incase garbage inside
ser.reset_input_buffer()
ser.reset_output_buffer()

def currentSensor():
	ser.reset_input_buffer()
	ser.write(("o \r").encode())
	curValue = (ser.readline().decode("ascii"))
	return float(curValue.rstrip())	
	
def voltageSensor():
	ser.reset_input_buffer()
	ser.write(("i \r").encode())
	volValue = (ser.readline().decode("ascii"))
	return float(volValue.rstrip())		
	
def MainVoltage():
	ser.reset_input_buffer()
	ser.write(("b \r").encode())
	volValue = (ser.readline().decode("ascii"))
	return float(volValue.rstrip())	

def sendMotorVel():
	ser.write(("v 64 64 \r").encode())

def printPID():
	ser.reset_input_buffer()
	ser.write(("p \r").encode())
	PIDgains = (ser.readline().decode("ascii"))
	return float(PIDgains.rstrip())

def stop():
	ser.write(("s \r").encode())	
