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
	ser.write(("t \r").encode())
	volValue = (ser.readline().decode("ascii"))
	return float(volValue.rstrip())		

def enablePrint():
	ser.write(("p \r").encode())

def stop():
	ser.write(("s \r").encode())	
