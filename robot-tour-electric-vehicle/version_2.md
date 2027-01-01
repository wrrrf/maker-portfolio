## [PREVIOUS VERSION](version_1.md) [NEXT VERSION](version_3.md) [BACK](README.md) [HOME](../README.md)

# VERSION 2 (USC)
## Time to make it closed loop :).
Attempts to make it closed loop were made before with an IMU, but they never got anywhere because no matter how much calibration I did the gyro still drifted a lot more than acceptable.  
To make it closed-loop I chose to copy my peers and use odometry. However, I didn't like that odometry relies on the main wheels maintaining traction. I decided to use separate odometry pods instead of the main wheels. The main driving wheels can slip easily because the static friction has to move the whole robot. Separate odometry wheels don't have to do this, so the slip a lot less.  

I also switched to TMC2209 drivers instead of drv8825. I bought them before implementing the odometry wheels because they were advertised to have stall detection (which I very soon realized is mostly for sensorless homing and not avoiding skipped steps).

![finalrobor](gallery/finalcad.png)  
The odometry wheels are slightly preloaded against the ground to maintain grip.  

[code ran at USC](https://github.com/wrrrf/robot/blob/eb2a8d191cac34e53f6d21f437aa791a9ce836b4/robot_main.py)  
[encoder code from USC](https://github.com/wrrrf/robot/blob/eb2a8d191cac34e53f6d21f437aa791a9ce836b4/encoder.py)

I was unable to find a video of my robot running at USC, but what happened was it kept heading very well throughout the run, but my code at the time compensated for heading error by adjusting the amount turned on the turns, and did not actively correct heading. This meant heading error during a run would persist as lateral drift, and my robot eventually drifted into a block and spun around. Additionally, the odometry was implemented on a pretty tight schedule and was using the analog out on my as5600 encoders, which was subject to noise. The robot almost had a really good run until it caught a block :c.  

# VERSION 2.1 (GGSO)  
The only change this time was switching from adc to i2c, pretty much eliminating the noise issues from last time.  
[new encoder code](https://github.com/wrrrf/robot/blob/c7d7c239cd80b05e6e55e7861b25a9c30f3dd54b/encoder.py)  
This isn't the commit from GGSO, rather it is the code from around regionals (I am pretty bad about using git for most of this year). The encoder code should have stayed the same, though.  

# VERSION 2.2 (REGIONALS/UCSD)  
I finally made the robot make heading adjustments mid-movement, getting rid of most of the lateral drift. I am using band-bang control rather than PID control here, but it worked well enough. At regionals my robot broke (one of the encoders got fried, magic blue smoke and all). I'm not entirely sure what fried the encoder, my stepper drivers are supposed to prevent inductor flyback. It probably had something to do with me dropping the robot the night before . . . (I tested it right after dropping it and it worked fine . . .).

At UCSD it actually worked and got 2nd place :))).  

<video controls style="width: 50%; height: auto;" preload="metadata">
  <source src="gallery/UCSD.mp4" type="video/mp4">
  Your browser does not support the video tag.
</video>  
This video is sped up by 2 times (otherwise its 72 seconds of very slow robot footage).  

## [PREVIOUS VERSION](version_1.md) [NEXT VERSION](version_3.md) [BACK](README.md) [HOME](../README.md)
