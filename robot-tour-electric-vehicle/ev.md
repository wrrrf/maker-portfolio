## [PREVIOUS VERSION](version_2.md) [BACK](README.md) [HOME](../README.md)

# ELECTRIC VEHICLE
## this is in the same section as robot tour because it is literally just my robot from robot tour, modified slightly.

The first thing I did was write a PIO driver for my steppers. Using PIO allows my main cores on the pico to do logic instead of babysitting the steppers, and it also allows my steppers to go much faster (up to 100000 steps/s as opposed to less than 500 steps/s), which is necessary since EV requires much higher speeds. The second thing I did was to rewrite the whole kinematic system. Instead of moving a certain amount of distance while holding a constant heading, my robot now chases a setpoint (PID for forward/backward distance from the expected location, stanley controller for crosstrack error). Chasing a setpoint requires my robot to know where it is, so I also made my encoder code integrate position instead of just tracking heading. Additionally, the EV uses a quadratic speed profile (x-axis is time, y-axis is speed), which is better because it accelerates harder when slow, where the motor has more torque, and less when faster, where the motor has less torque. One of my friends, (greyson tran) helped me a lot with this (for example, I would send him a graph of my robot's movement and ask his opinion on what is wrong, or ask him how one might implement a stanley controller with diffy instead of an actual forward steering axle). All code is written by me, though.
PIO code: [pio](https://github.com/wrrrf/robot/blob/b68e6c5ca92eb9486d6943a7b959680170964dab/stepper_driver.py)  

Mr. gemini helped me quite a bit with debugging the PIO code because this is my first time actually writing assembly (initial logic is mine, though). Also, one of my friends (greyson) pointed out that I could have just used the pwm pins to step the stepper instead of this . . .  

[finished code for stepper EV](https://github.com/wrrrf/robot/tree/6a962de42297c99e7bc6b1f13eeaf42a18681d00)  
I finally cleaned up my filesystem, start from main.py, drivers for encoders/motors/etc. are in the respective .py files, logic is in ev.py.  

Steppers ended up being to slow and would stall when trying to accelerate at higher speeds, so I switched to dc motors, which while they have lower torque at low speeds, they do not stall when saturated and perform better at higher speeds (and are also much lighter and more efficient). My code was pretty well abstracted so all I had to do in theory was swap the stepper driver for a motor driver, and that is in essence what was done (except with great difficulty because a dc motor driver is a lot more complicated). The robot also had a peculiar issue of spinning out when accelerating, which I initially thought was a problem with my code or my gains for PID/Stanley controller, but it ended up being due to my robot being too light. You see, the pre-load of the encoder wheels means my main wheels get less grip. Increasing the weight makes the effect of the preload smaller in proportion to the weight, so in this case adding weight does increase the amount of acceleration I can do without slipping.  

pic of the finished product:  
![ev](gallery/ev.png)  
Unfortunately, I don't have a video of the thing running, (tryouts is pretty rarely recorded). Performance was acceptable, it pushed the water bottle beyond the bonus line and got reasonably close to the target point (I don't remember how far, in the ballpark of 5cm or so).

## [PREVIOUS VERSION](version_2.md) [BACK](README.md) [HOME](../README.md)
