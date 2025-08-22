import matplotlib.pyplot as plt
import csv
import numpy as np 
import os, time

from scipy import stats

#use Tkinter to open a file which we want
from Tkinter import *
import Tkinter, Tkconstants, tkFileDialog

#open the file that we want 
cwd = os.getcwd()
root = Tk()
root.filename = tkFileDialog.askopenfilename(initialdir = cwd,title = "Select file",filetypes = (("txt files","*.txt"),("jpeg files","*.jpg"),("all files","*.*")))
f = open(root.filename, "r")
root.withdraw()

#read that file
my_txt1 = root.filename.split('/')[-1].split('.txt')[0]
text = f.read()

#plotting
t = []
vol = []


with open(root.filename,'r') as csvfile:
	plots = csv.reader(csvfile, delimiter=',')
	for idx, row in enumerate(plots):
		if idx == 0:
			t0 = float(row[0])
			
		t.append(float(row[0])-t0)
		vol.append(float(row[1]))

np_t = np.array(t).reshape((-1, 1))
np_vol = np.array(vol).reshape((-1, 1))

np_outputAll = np.hstack((np_t,np_vol))
np.savetxt(my_txt1+'_fixed.txt', np_outputAll, delimiter=',',fmt='%2.4f')


fig = plt.plot(t,vol, 'b', label='Voltage', linewidth=3)

plt.legend()

plt.plot(t,20*np.ones(len(t)),'r')

plt.autoscale(enable=True, axis='x', tight=True)
plt.xlabel('Time(seconds)')
plt.ylabel('Vol(V)')
plt.title(my_txt1)
plt.ylim(19.5,20.5)
plt.grid(True)


#Save image into full size 
fig = plt.gcf()
fig.set_size_inches((20, 11), forward=False)
fig.savefig(my_txt1+'.png', dpi=50)

#will not stop the figure if use this
plt.show()
plt.draw()

#the figure will be closed after 3s
#plt.show(block=False)
#plt.draw()
#time.sleep(3)

plt.close()
