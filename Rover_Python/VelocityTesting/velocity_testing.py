import serial
import math, time, os
import numpy as np
import sys
import libRover as robot
	

try: 
	mode = str(input("Enter mode: s to start testing  "))

	if(mode == 's'):
		
		t = 0
		test_t = 3		
		robot.sendMotorVel()
		
		while t < test_t:									
			start = time.time()	
			print(t)
			t = t + time.time() - start
			
		robot.stop()	
		print('\n\nDone')
				
## Ctrl + c to stop robot
except KeyboardInterrupt:
        # Close serial connection
	robot.stop()     
	print('\n\n		Stop!!! See you again!')
