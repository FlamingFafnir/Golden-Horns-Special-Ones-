/* This is an example of Movement for the Tetrix Prism
 */


#include <PRIZM.h>    // Include PRIZM Library

PRIZM prizm;          // Instantiate an object named prizm




void setup() {

  prizm.PrizmBegin(); // Initiates the PRIZM controller - must be called in the setup of each PRIZM sketch
  prizm.setMotorInvert(2,1);

}

void loop() {

  prizm.setMotorTarget(1,360,1570);   // Spin DC motor 1 at a constant 360 degrees per second and stop when encoder count reaches 157 ticks(1 cm)
                                      /* For the tetrix prism, the ticks per rotation is 3965 and the diameter of the wheel is 8cm. 
                                        Therefore, distance travelled by the robot in one rotation is pi*diameter.
                                        After calculation, The motor has to go aprox. 157 steps to go 1 cm.
                                      */

  prizm.setMotorTarget(2,360,1570);      // Spin DC motor 2 at 360 degrees per second to the same position

  delay(4000);    // wait here for 4 seconds, and repeat 
   
  prizm.resetEncoders(); // Reset the encoder counts to Zero                                   
}
