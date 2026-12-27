# NEW SEASON NEW RULES 0_o  
The new rules require that all propulsion comes from "air pressure", so no more wheel strategy :c. That being said, relays are now allowed. This season's hovercraft will use relays to pulse the motor, and then when 
the target time is almost reached, the hovercraft will go full send. This way, the hovercraft is always either off or running at full power. When it is off the hovercraft is stationary on the ground. At full power, 
gravity's effect is negligible compared to the thrust of the hovercraft. This is how I will achieve consistency this time around.  

The circuitry consisted of 4 parts:  
1. A relay oscillator to pulse the hovercraft in the pulsing phase of the run
2. A RC circuit with an adjustable delay. When this delay finished, this circuit locks to hovercraft to full power until it is turned off or reset is pressed.
3. A car relay (later 2). This relay is switched by both the oscillator and the RC circuit, and the car relay switches power to the motor.
4. A reset switch. This switch resets the RC circuit, it is mounted at the front and is depressed when the starting block is in place, and is lifted when the block is removed. It also freezes the pulsing circuitry and locks to motor to full power until it is let go. Locking the motor to full power while the block is in place ensures the hovercraft will cross the starting line when the block is lifted (as the run time only starts when the hovercraft crosses the starting line).
Heres the circuit:
![circuit](gallery/circuitannotated.png)  
