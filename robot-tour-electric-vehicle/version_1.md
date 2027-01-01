## [HOVERCRAFT](../hovercraft/README.md) [NEXT VERSION](version_2.md) [BACK](README.md) [HOME](../README.md)

# Version 1!!
### So at this point I don't know what I'm doing . . . like at all . . .
I have never done anything like this (controlling motors, building a robot, powering it, etc.). All I know are some programming languages (mostly python and java, a little bit of C/C++). The plan was to use 2 steppers (these seemed easy to do, the rationale at the time was that my 3d printer uses them so they
should be accurate enough), and control them using an Arduino UNO.  

The code for the robot is [here](gallery/robot_v1_code.cpp). You may notice it is not in it's own git repo. For whatever reason I did not have this version controlled (in fact I had to dig around in ~/.cache to find this, it was not in locations I normally store things in). Good times.

The code reads a list of commands, in this case stored directly in the code as an array of strings. The commands are first preprocessed to determine the time each command gets, then each command is ran by the robot. The code I yanked from the cache happened to have some test commands in it, you can see them starting from line 21 :).  

This is what the physical robot looked like (you may notice that my early designs lack concrete CAD files, for these tryout devices I was really concerned about print time and tried to keep 3d printing to a minimum):

![nestofwires](gallery/firstrobot.jpg)  
This is not what was ran at tryouts, I could not find a picture of the tryouts robot. However, the tryouts one was completely identical aside from the cooling fan (which I removed, it was unnecessary after adding heatsinks I stole from some other stepper driver), and the tires, which were replaced with some of those rubber bracelets that schools give out during awareness week or something (the ones in this picture were used to bundle vegetables at the supermarket (namely scallions) before being used on my robot).

I used an arduino uno to control 2 nema 17 stepper motors. To drive the motors, I used 2 drv8833 double-h bridge drivers. These drivers are bad but I do not know yet. They are not current limited, and as a result one motor can starve the other of current.  

This robot cannot go in a straight line at all. It's probably a combination of poor print quality on the wheels, poor traction, and most importantly, non-current limited drivers.  
At tryouts it curved right off the track both times.

# Version 1.1
So this version did get version control, but the repo is very messy and has a ton of unused imports/libraries. Anything with a component name on it (ex. mpu6050.py), with Piicodev in the name, or vector3d are libraries that I imported while experimenting with an IMU, which ended up drifting way too much. These persist for a lot longer than the probably should before being cleaned up. 

In this version I switched from an arduino uno to a pico 2, which is far more powerful and can run python (I will use micropython) (which I am FAR more familiar with compared to C++). I also switched from drv8833 to 8825, the latter of which is current-limited which should help with the curving. The codebase is now over multiple files. The structure is still the same, (read, preprocess, execute), but now things are split into their own files. main.py runs when the pico is powered on and handles listening for the button press to start the run, it also contains the commands and acts as a linker of sorts for the other code. robot.py is where most of the logic for following commands are, and there is also a stepper driver that I wrote because I thought it would be faster than using a library for some reason.  

[main.py](https://github.com/wrrrf/robot/blob/277dbb02b457b062d25f87c55cf21db0ced016d4/main.py) [robot.py](https://github.com/wrrrf/robot/blob/277dbb02b457b062d25f87c55cf21db0ced016d4/robot_basic.py) [stepper driver](https://github.com/wrrrf/robot/blob/277dbb02b457b062d25f87c55cf21db0ced016d4/stepper_driver.py)

Mechanically, the robot is pretty much identical. The chassis is now fully 3d printed, I guess.  
![thingy](gallery/firstpico.png)  
The bracelets I got for free from red ribbon week at my school are visible in this picture. You can also see an IMU mounted, this was not used at competition. In this picture, the drivers are still 8833 but 8825 was installed later.

While switching drivers did reduce the amount of curving, the robot still curved. It was probably because the steppers still skip steps on harder accelerations, and the wheels also slip.  

## [HOVERCRAFT](../hovercraft/README.md) [NEXT VERSION](version_2.md) [BACK](README.md) [HOME](../README.md)
