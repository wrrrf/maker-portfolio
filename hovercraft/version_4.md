## [ROBOT/EV](../robot-tour-electric-vehicle/README.md) [PREVIOUS VERSION](version_3.md) [BACK](README.md) [HOME](../README.md)

# NEW SEASON NEW RULES 0_o  

## VERSION 4
The new rules require that all propulsion comes from "air pressure", so no more wheel strategy :c. That being said, relays are now allowed. This season's hovercraft will use relays to pulse the motor, and then when 
the target time is almost reached, the hovercraft will go full send. This way, the hovercraft is always either off or running at full power. When it is off the hovercraft is stationary on the ground. At full power, 
gravity's effect is negligible compared to the thrust of the hovercraft. This is how I will achieve consistency this time around. The faster the hovercraft the better, since the acceleration due to gravity is proportionally smaller on a faster hovercraft. To make my hovercraft faster, I swapped out the RS-360 form factor motor for a RS-550 form motor, and used a larger propeller (7(?) inch 2-bladed propeller (not sure because I cut the prop down from 9 inches and cannot find it at the moment) to a 9 inch 3-bladed propeller. The new prop turned out to be too big for the motor, and the motor overheats quickly. This is deemed a worthy tradeoff since A. I would have to buy and wait for a new propeller to ship. B. It gets me more thrust for the same motor (even if efficiency is lower) and C. My hovercraft doesn't run for more than 3 or 4 seconds at a time, due to the pulsing system, so it shouldn't get hot enough under expected operating conditions to pose a problem.

Also the rules changed: The hovercraft gets bonus points for carrying up to 1kg of nickels (the more the better up to a max of 1kg). I won't go into to much detail about this, I just added bins to hold nickels where I could fit them.

The circuitry consisted of 4 parts:  
1. A relay oscillator to pulse the hovercraft in the pulsing phase of the run
2. A RC circuit with an adjustable delay. When this delay finished, this circuit locks to hovercraft to full power until it is turned off or reset is pressed.
3. A car relay (later 2). This relay is switched by both the oscillator and the RC circuit, and the car relay switches power to the motor.
4. A reset switch. This switch resets the RC circuit, it is mounted at the front and is depressed when the starting block is in place, and is lifted when the block is removed. It also freezes the pulsing circuitry and locks to motor to full power until it is let go. Locking the motor to full power while the block is in place ensures the hovercraft will cross the starting line when the block is lifted (as the run time only starts when the hovercraft crosses the starting line).

Heres the circuit:
![circuit](gallery/circuitannotated.png)

The RC circuit timing was adjusted by changing the capacitance. While changing the resistance is easier, I don't think it changes the time it takes for a relay to close from a full charge (since the relay needs a certain amount of voltage to hold open, increasing resistance, while it drains the capacitor slower it also reduces voltage across the relay coil.). The capacitance is changed by connecting capacitors in parallel with each other via switches. I ended up needing a TON of capacitors (it totaled to somewhere around 72000 uF).  

My initial build was quite messy  
![messssyyyyyy](gallery/hovermessy.png)  
All of the circuitry is stored in those boxes with wires coming from them up front. I initially planned on storing them circuitry inside of the hovercraft, but changed my mind when a teammate thought it might be difficult to maintain (I agreed). The new design is probably less maintainable . . .  
  
![cavity](gallery/hovercavity.png)  
The internal cavity. The holes are to route wires, there is a bottom cover not shown in this picture that covers all of this up. The hole does not leak air from under the hovercraft.  

![cover](gallery/hovercover.png)  
the bottom cover. it is mounted with screws.  

This build ended up being pretty bad. Not only is it nearly impossible to maintain, it also was very slow (slow is bad because it means the acceleration due to gravity will be proportionally larger compared to the acceleration from thrust). I initially thought the lack of speed was due to my new hovercraft being to heavy (nearly 4.5 kg!!), so as a result I set out to cut weight from my next version.  

I cut weight by:  
1. removing the internal cavity (these add a bunch of extra walls when 3d printing).
2. reducing the wall thickness from 2mm -> 1.2mm (I could probably throw the hovercraft through a window no problem before because it was that beefy)
3. condensing the circuitry (I will get into how I did this later)
4. This is now version 4.1 but I don't know where to put the header without making it slightly confusing  


## VERSION 4.1

CAD model:  
![yayy cad](gallery/newhoverfinal.png)  
Most of the circuitry's weight came from the huge amount of capacitors. To reduce the amount of capacitors needed to achieve a certain amount of delay I switched from 9v to 5v relays, which allowed me to increase the R part of the RC circuit a bit (I still change capacitance to adjust the time). For the delay circuit, I went even further and used a 5v reed relay, which had a much higher coil resistance than a typical relay, and it drained the capacitors even more slowly. I was able to reduce the capacitance requirement from 72000 uF to 40000 uF, just about halving the weight due to capacitors, as well as making the circuitry far more compact. Instead of spreading the circuity over many boxes, it was condensed into 1, further reducing weight and making the hovercraft more maintainable (no mess of wires to work around).  

Heres a video of it running:  

<video controls style="width: 50%; height: auto;" preload="metadata">
  <source src="gallery/newhover.mp4" type="video/mp4">
  Your browser does not support the video tag.
</video>  

This was a slightly earlier version of my hovercraft, before I added the lids, so some nickels fell out.

This run got first place at Mira Loma invitational in December of 2026 :))

## [ROBOT/EV](../robot-tour-electric-vehicle/README.md) [PREVIOUS VERSION](version_3.md) [BACK](README.md) [HOME](../README.md)
