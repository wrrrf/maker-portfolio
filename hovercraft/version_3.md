## [NEXT VERSION](version_4.md) [PREVIOUS VERSION](version_2.md) [BACK](README.md) [HOME](../README.md)

# VERSION 3 (nats hovercraft :3)
This time instead of using a fan to propel the hovercraft, I used a motor and a wheel. This is much better because the force due to gravity is negligible in comparison to the torque from a motor, no matter the speed. 
To adjust the time of the hovercraft I just swapped out some gears.

## FIRST PROTOTYPE
In order for the wheel to maintain traction, it must be pressed against a surface. Normally gravity does this. However, since my hovercraft must hover, the wheel cannot touch the ground, so I cannot take advantage
of gravity. Instead, the wheel is mounted sideways and grips the side of the track (which is legal, unlike on the bottom). In order to grip the side of the track, it must have some sort of force pushing sideways. 
My first design bled air out of the skirt to attempt to push the hovercraft sideways.  
![nozzles](gallery/nozzles.png)  

The design looked something like this:  
![natsp1iso](gallery/natsp1iso.png)  
The arm that the wheel is mounted on is allowed pivot a little bit and is loaded with a rubber band; this is to prevent bounce, as the stiff arm would bounce when the hovercraft hit the side, preventing proper traction  

This design did not end up working, as the thrust from the bleed air proved to be far too weak to keep the hovercraft sufficiently pressed against the side.  

## SECOND "PROTOTYPE" (it never really became a prototype, only some parts were printed and tested).
The next idea that I tried was to, through a gearbox, drive a propeller with the same motor that drives the impeller (since we are limited to 2 motors, 1 of them is used for the wheel).  
![hopoo](gallery/gearbox.png)  
While this may have worked if I kept at it for longer, a better idea came up. The few prototypes I built proved to be too weak to handle the torque required to spin both the impeller and propeller.  

## FINAL NATIONALS HOVERCRAFT
![natscadmodel](gallery/natsfinaliso.png)  
Ignore any modifications too the hull, those are not present on the actual hovercraft (The hull remains the same from v2, I cadded an upgraded hull but could not justify 14 hours of printing for the upgrades 
since getting the thing working was more important).  

The way I settled on for keeping the wheel pressed against the wall was spring loading the hovercraft against the opposite wall. In order to do this, the hovercraft must span both walls, which are 45cm apart by the hovercraft rules. However, by the same rules, the hovercraft must fit in a 40x40x40 box. The rules say a box, not that the hovercraft cannot exceed 40 cm in any measurement, and since the diagonal of a square is longer than it's sides, I was able to make the hovercraft span 45cm while fitting in a 40x40x40 box at the cost of reducing the distance between wheels on the same side, which resulted in less stability and more required tuning to prevent the thing from getting stuck (too much tension) or twisting itself out of alignment (too little tension).  

### Heres a video of it running:  

<video controls style="width: 50%; height: auto;" preload="metadata">
  <source src="gallery/hoverwheel.mp4" type="video/mp4">
  Your browser does not support the video tag.
</video>  

Oh yeah, I also changed the impeller casing to make the protective shielding easier to mount and less sketchy. I also heard that having a bell inlet improves impeller efficiency (not that it's needed here).

## This hovercraft got 8th at nationals :3

## [NEXT VERSION](version_4.md) [PREVIOUS VERSION](version_2.md) [BACK](README.md) [HOME](../README.md)
