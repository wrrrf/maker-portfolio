# VERSION 2
## Time to make it closed loop :).
Attempts to make it closed loop were made before with an IMU, but they never got anywhere because no matter how much calibration I did the gyro still drifted a lot more than acceptable.  
To make it closed-loop I chose to copy my peers and use odometry. However, I didn't like that odometry relies on the main wheels maintaining traction. I decided to use separate odometry pods instead of the main wheels. The main driving wheels can slip easily because the static friction has to move the whole robot. Separate odometry wheels don't have to do this, so the slip a lot less.  

![finalrobor](gallery/finalcad.png)  
The odometry wheels are slightly preloaded against the ground to maintain grip.  


