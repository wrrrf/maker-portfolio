# Version 1!!
### So at this point I don't know what I'm doing . . . like at all . . .
I have never done anything like this (controlling motors, building a robot, powering it, etc.). All I know are some programming languages (mostly python and java, a little bit of C/C++). The plan was to use 2 steppers (these seemed easy to do, the rationale at the time was that my 3d printer uses them so they
should be accurate enough), and control them using an Arduino UNO.  

The code for the robot is [here](gallery/robot_v1_code.cpp). You may notice it is not in it's own git repo. For whatever reason I did not have this in a git repo (in fact I had to dig around in old caches to find this, it was not in locations I normally store things in). Good times. The code seems to have corrupted? sorta? (lines 36-60 have some weird stuff going on, it seems that 

The code reads a list of commands, in this case stored directly in the code as an array of strings. The commands are first preprocessed to determine the time each command gets, then each command is ran by the robot. The code I yanked from the cache happened to have some test commands in it, you can see them starting from line 21 :).  

This is what the physical robot looked like (you may notice that my early designs lack concrete CAD files, for these tryout devices I was really concerned about print time and tried to keep 3d printing to a minimum):

![nestofwires](gallery/firstrobot.jpg)  
This is not what was ran at tryouts, I could not find a picture of the tryouts robot. However, the tryouts one was completely identical aside from the cooling fan (which I removed, it was unnecessary after adding heatsinks I stole from some other stepper driver), and the tires, which were replaced with some of those rubber bracelets that schools give out during awareness week or something (the ones in this picture were used to bundle vegetables at the supermarket (namely scallions) before being used on my robot).
