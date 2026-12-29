## [NEXT VERSION](version_3.md) [PREVIOUS VERSION](version_1.md) [BACK](README.md) [HOME](../README.md)

# VERSION 2
## There really isn't much to show here, documentation at this point is still very poor. (whether or not it would be easy to make a maker portfolio on the topic was not one of my concerns at the time, I mostly have cad files and lists of what went good and what went bad and what I wanna change)
I got rid of all the foam and made it fully 3d printed. Doesn't improve competition performance but make the thing more durable. I did this to make the hovercraft more consistent, as the somewhat fragile foam hovercraft was a pain to maintain and also damage could alter the behavior of the hovercraft (not good for consistency). It also means the cg is always in the same spot.

---
## I have a CAD model this time!!! :)
![so sugoi cad model :3](gallery/hoverv2iso.png)  
the holes are mounting holes for boxes to hold my potentiometer and battery.

## I got a bunch of data this time!!! (a lack of data was NOT the issue, I'll explain later)

![hovercraft data](gallery/hoverdata.png)  
x-axis is the time desired, the y-axis is the potentiometer setting (setting is completely arbitrary, I drew like 50 tick marks on the potentiometer then numbered them from 1 to 50 or so (I think it was 55), the y-axis tells me what number to spin the potentiometer too).

Video of it running :)  
<video controls style="width: 50%; height: auto;" preload="metadata">
  <source src="gallery/oldesthover.mp4" type="video/mp4">
  Your browser does not support the video tag.
</video>  


## Performance

Welll I placed 6th at regionals :))) . . . with 50% error. (TT 18 seconds, actual time 9 seconds).  
At this point I've realized that the issue is not my data collection. Instead, the issue is that the track for hovercraft is never flat. If I apply a constant force using the fan, the hovercraft *should* accelerate at a constant acceleration, and the same acceleration will give the same time given the distance traveled is the same. However, since the track is not flat, there is a force due to gravity on the hovercraft, which changes the acceleration. Each track has a different amount of unevenness, so this acceleration due to gravity is *always different* making it incredibly inconsistent. Diagram for reference I guess:
![muh art](gallery/unflatdiagram.png)
Of course, the unevenness of a track is imperceptible, but even a 0.5 degree slope causes tons of issues (not to mention that a track is often not a constant slope but rather squiggle). My hovercraft is effectively frictionless, so friction can be for the most part ignored.
Source for the 0.5 degree number:
Say we have a target time of 18 seconds.  
D = 1/2 a * t^2; 2D/t^2 = a; a = 2D/t^2  
we will use D = 1.85m, t=18s  
a = 0.0114 m*s^-2

acceleration due to gravity at 0.5 degrees:
a = g sin (0.5 deg) = 0.0855 m*s^-2, or **ALMOST 8X THE ACCELERATION REQUIRED TO ACHIEVE A TT OF 18 SECONDS** 

# VERSION 2.1  
## no physical changes were made. Instead the method for calculating what I should put my potentiometer too was changed.

Rather than only taking in target time, I tried to measure the "unevenness" of the track. It was done like this:  
![funnylevelactivities](gallery/leveldiagram.png)  
The level was first made level on the track, with the help of 2 adjustable blocks. Then measurements for the distance between the level and the ground are taken (in this case 5, the picture probably shows 6 because counting is hard). Those measurements are then used to approximate the slope of the track for each interval (diagram for reference):  
![funnylevelapprox](gallery/levelapprox.png)  
The slopes for each interval then go into a C program loaded onto a ti-84, which spits out the required acceleration, which then can be plugged back into the equation I showed before (the desmos screenshot, that takes time as in input, not acceleration, so acceleration can be converted into a time via D = 1/2 a * t^2).

This didn't end up working, I'm not sure why because this was abandoned for a simpler and likely superior strategy right after UCSD invitational. A theory I had was just that there are not enough measurement points, so the approximation was not close enough. Or my math could have just been wack. You can see for yourself [here](https://github.com/wrrrf/hovercraft/blob/main/hovercraft.c) (the math and physics is done by me, google gemini fixed some (a lot of) non-convergence bugs with the solver though).  

## [NEXT VERSION](version_3.md) [PREVIOUS VERSION](version_1.md) [BACK](README.md) [HOME](../README.md)
