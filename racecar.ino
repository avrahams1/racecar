#include <AFMotor.h>
#include <SoftwareSerial.h>

#define DEFAULT_SPEED (200)
#define TRIANGLE_SPEED (180)
#define X_SPEED (90)
#define CIRCLE_SPEED (255)

AF_DCMotor leftRearMotor(1); 
AF_DCMotor leftFrontMotor(2); 
AF_DCMotor rightRearMotor(3); 
AF_DCMotor rightFrontMotor(4);

SoftwareSerial BTSerial(10, 11); // RX, TX

void setup() {
   BTSerial.begin(9600); // must match your Bluetooth module baud

   Serial.begin(9600);   // for debugging
   Serial.println("Bluetooth Motor Test Ready");
}


// Move forward at given speed
void goForward(uint8_t speed) {
    moveMotor(leftFrontMotor, FORWARD, speed);
    moveMotor(leftRearMotor, FORWARD, speed);
    moveMotor(rightFrontMotor, FORWARD, speed);
    moveMotor(rightRearMotor, FORWARD, speed);
}

// Move backward at given speed
void goBackward(uint8_t speed) {
    moveMotor(leftFrontMotor, BACKWARD, speed);
    moveMotor(leftRearMotor, BACKWARD, speed);
    moveMotor(rightFrontMotor, BACKWARD, speed);
    moveMotor(rightRearMotor, BACKWARD, speed);
}

// Turn left (rotate in place)
void turnLeft(uint8_t speed) {
    moveMotor(leftFrontMotor, BACKWARD, speed);
    moveMotor(leftRearMotor, BACKWARD, speed);
    moveMotor(rightFrontMotor, FORWARD, speed);
    moveMotor(rightRearMotor, FORWARD, speed);
}

// Turn right (rotate in place)
void turnRight(uint8_t speed) {
    moveMotor(leftFrontMotor, FORWARD, speed);
    moveMotor(leftRearMotor, FORWARD, speed);
    moveMotor(rightFrontMotor, BACKWARD, speed);
    moveMotor(rightRearMotor, BACKWARD, speed);
}

// Stop all motors
void stopAll() {
    moveMotor(leftFrontMotor, RELEASE, 0);
    moveMotor(leftRearMotor, RELEASE, 0);
    moveMotor(rightFrontMotor, RELEASE, 0);
    moveMotor(rightRearMotor, RELEASE, 0);
}

void moveMotor(AF_DCMotor& motorRef, uint8_t direction, uint8_t speed) 
{
  if (&motorRef == &leftFrontMotor && (direction == FORWARD || direction == BACKWARD))
  {
    direction = direction == FORWARD ? BACKWARD : FORWARD;
  }

  motorRef.setSpeed(speed);
  motorRef.run(direction);
}

void loop() {
  static int speed = DEFAULT_SPEED;

  if (BTSerial.available()) {
    char cmd = BTSerial.read();
    Serial.print("Received command: ");
    Serial.println(cmd);

    switch(cmd) {
      case 'F': 
        goForward(speed); 
        break;
      case 'T': // triangle
        speed = TRIANGLE_SPEED;
        break;
      case 'B':
        goBackward(speed); 
        break;
      case 'X':
        speed = X_SPEED;
        break;
      case 'L':
        turnLeft(speed); 
        break;
      case 'C':
        speed = CIRCLE_SPEED;
        break;
      case 'R':
        turnRight(speed); 
        break;
      case 0:
        speed = DEFAULT_SPEED;
        break;
      case 'S':
      default:
        stopAll(); 
        break;
    }
  }
}