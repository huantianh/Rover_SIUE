import serial
import math, time, os
import numpy as np
import sys
import libRover as robot

#folder where saving all the data
save_folder = "save_data/"
current_directory = os.getcwd()
save_directory = os.path.join(current_directory, save_folder)
	

try: 
	mode = str(input("Enter mode: s to start testing  "))

	if(mode == 's'):

		# ~ enablePrint()
		
		
		t = 0
		test_t = 5
			
		while t < test_t:
		
			file = open(save_folder + "voltageSensor_reading"+".txt","a")		
			start = time.time()
			
			vol_value = robot.voltageSensor()
			
			time_running = time.time()
			
			data_vol = float(vol_value)
			print(data_vol)
			file.writelines(str(time_running)+' , '+str(data_vol)+"\n")	
			
			elapsed_time = (time.time() - start)
			t = t + elapsed_time
			
		robot.stop()	
				
## Ctrl + c to stop robot
except KeyboardInterrupt:
        # Close serial connection
	robot.stop()     
	print('\n\n		Stop!!! See you again!')
