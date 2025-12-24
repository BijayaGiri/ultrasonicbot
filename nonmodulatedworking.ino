const int trigPin = 3;

const int echoPin = 4;

int motor1pin1 = 5;  // PWM pin

int motor1pin2 = 6;  // PWM pin

int motor2pin1 = 9;  // PWM pin

int motor2pin2 = 10;  // PWM pin

int buzzerpin = 11;



int forwardSpeed = 120; 
int reverseSpeed = 100;  
int turnSpeed = 80; 
int currentSpeed = 0;
bool moveleft = false;
bool moveright = false;
long duration;
float distance;
unsigned long reverseStartTime = 0;
const unsigned long MAX_REVERSE_TIME = 2000;


void setup() {
  Serial.begin(9600);
  pinMode(motor1pin1, OUTPUT);
  pinMode(motor1pin2, OUTPUT);
  pinMode(motor2pin1, OUTPUT);
  pinMode(motor2pin2, OUTPUT);
  pinMode(buzzerpin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  delay(200);
  Serial.println("Robot System Started with SMOOTH PWM Control");
  Serial.println("Speed Settings (0-255):");
  Serial.print("Forward: ");
  Serial.println(forwardSpeed);
  Serial.print("Reverse: ");
  Serial.println(reverseSpeed);
  Serial.print("Turn: ");
  Serial.println(turnSpeed);
  Serial.println("(Lower values = slower/smoother)");
}


float distanceCalc() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  if (duration == 0) {
    return -1;
  }
  float calcDistance = duration * 0.0343 / 2;
  if (calcDistance <= 0 || calcDistance > 1000) {
    return -1;
  }
  return calcDistance;
}



void moveLeft() {

  moveleft = true;

  moveright = false;


  analogWrite(motor1pin1, 40); 
  digitalWrite(motor1pin2, LOW);

  analogWrite(motor2pin1, turnSpeed);  

  digitalWrite(motor2pin2, LOW);

  Serial.print("Turning LEFT smoothly at speed: ");

  Serial.println(turnSpeed);
}



void moveRight() {

  moveleft = false;

  moveright = true;

  analogWrite(motor1pin1, turnSpeed); 
  digitalWrite(motor1pin2, LOW);

  analogWrite(motor2pin1, 40);  // Right motor VERY slow forward

  digitalWrite(motor2pin2, LOW);

  // Option 2: Sharper turn (only left motor)

  // analogWrite(motor1pin1, turnSpeed); // Left motor forward

  // digitalWrite(motor1pin2, LOW);

  // digitalWrite(motor2pin1, LOW); // Right motor STOP

  // digitalWrite(motor2pin2, LOW);

  Serial.print("Turning RIGHT smoothly at speed: ");

  Serial.println(turnSpeed);
}


// SMOOTH REVERSE - BOTH MOTORS AT SLOW SPEED

void moveReverse() {

  // Both motors backward at SLOW reverseSpeed

  digitalWrite(motor1pin1, LOW);

  analogWrite(motor1pin2, reverseSpeed);  // PWM for slow reverse

  digitalWrite(motor2pin1, LOW);

  analogWrite(motor2pin2, reverseSpeed);  // PWM for slow reverse

  Serial.print("Moving BACKWARD slowly at speed: ");

  Serial.println(reverseSpeed);
}


// SMOOTH FORWARD with optional adaptive speed

void moveForward(int speedVal = -1) {

  moveleft = false;

  moveright = false;

  if (speedVal == -1) speedVal = forwardSpeed;

  speedVal = constrain(speedVal, 0, 255);

  currentSpeed = speedVal;


  analogWrite(motor1pin1, speedVal);

  digitalWrite(motor1pin2, LOW);

  analogWrite(motor2pin1, speedVal);

  digitalWrite(motor2pin2, LOW);

  Serial.print("Moving FORWARD at speed: ");

  Serial.println(speedVal);
}


void stopRobot() {

  // Smooth stop - ramp down if moving fast

  if (currentSpeed > 100) {

    for (int s = currentSpeed; s >= 0; s -= 20) {

      analogWrite(motor1pin1, s);

      analogWrite(motor2pin1, s);

      delay(30);
    }
  }

  digitalWrite(motor1pin1, LOW);

  digitalWrite(motor1pin2, LOW);

  digitalWrite(motor2pin1, LOW);

  digitalWrite(motor2pin2, LOW);

  currentSpeed = 0;

  Serial.println("STOPPED");

  Runbuzzer();

  Stopbuzzer();
}


void Runbuzzer() {

  digitalWrite(buzzerpin, HIGH);

  delay(300);  // Shorter beep
}


void Stopbuzzer() {

  digitalWrite(buzzerpin, LOW);
}


// SMOOTH OBSTACLE AVOIDANCE with controlled movements

void avoidObstacle() {

  Serial.println("Starting SMOOTH reverse maneuver...");

  reverseStartTime = millis();

  moveReverse();  // Start slow reverse

  while (millis() - reverseStartTime < MAX_REVERSE_TIME) {

    float calculatedDistance = distanceCalc();

    if (calculatedDistance > 40) {  // More clearance for safety

      Serial.println("Enough clearance achieved");

      break;
    }

    delay(100);  // Check less frequently for smoother operation
  }

  // Smooth stop

  for (int s = reverseSpeed; s >= 0; s -= 30) {

    analogWrite(motor1pin2, s);

    analogWrite(motor2pin2, s);

    delay(50);
  }

  stopRobot();

  delay(50);  // Pause before turning

  Serial.println("Reverse complete, preparing to turn...");
}


// EVEN SMOOTHER TURN FUNCTION

void smoothTurn(bool turnLeft, int turnDuration = 800) {

  Serial.print("Executing SMOOTH ");

  Serial.print(turnLeft ? "LEFT" : "RIGHT");

  Serial.println(" turn...");

  unsigned long turnStartTime = millis();

  while (millis() - turnStartTime < turnDuration) {

    if (turnLeft) {

      // Progressive turn - starts slower, accelerates slightly

      int progressiveSpeed = map(millis() - turnStartTime, 0, turnDuration, 70, turnSpeed);

      analogWrite(motor1pin1, 30);  // Left motor very slow

      digitalWrite(motor1pin2, LOW);

      analogWrite(motor2pin1, progressiveSpeed);  // Right motor progressive speed

      digitalWrite(motor2pin2, LOW);

    } else {

      int progressiveSpeed = map(millis() - turnStartTime, 0, turnDuration, 70, turnSpeed);

      analogWrite(motor1pin1, progressiveSpeed);  // Left motor progressive speed

      digitalWrite(motor1pin2, LOW);

      analogWrite(motor2pin1, 30);  // Right motor very slow

      digitalWrite(motor2pin2, LOW);
    }

    delay(50);
  }

  stopRobot();
}


void loop() {

  float calculatedDistance = distanceCalc();

  Serial.print("Distance: ");

  Serial.print(calculatedDistance);

  Serial.print(" cm");

  // Check distance and control both motors

  if (calculatedDistance > 25 && calculatedDistance != -1) {

    // Path clear - move forward

    if (currentSpeed == 0) {

      // Starting from stop - accelerate smoothly

      Serial.println(" | Accelerating from stop...");

      for (int s = 0; s <= forwardSpeed; s += 20) {

        moveForward(s);

        delay(60);
      }

    } else {

      moveForward(forwardSpeed);
    }

    Serial.println();

  }

  else if (calculatedDistance <= 25 && calculatedDistance > 0) {

    Serial.println(" | Obstacle detected! Executing SMOOTH avoidance...");

    // Smooth deceleration before stopping

    if (currentSpeed > 0) {

      Serial.println("Slowing down before maneuver...");

      for (int s = currentSpeed; s >= 0; s -= 25) {

        moveForward(s);

        delay(50);
      }
    }

    stopRobot();

    delay(300);

    // Execute smooth avoidance maneuver

    avoidObstacle();

    // Choose turn direction (alternating)

    static bool turnLeftNext = true;

    if (turnLeftNext) {

      smoothTurn(true, 1000);  // Smooth left turn for 1 second

    } else {

      smoothTurn(false, 1000);  // Smooth right turn for 1 second
    }

    turnLeftNext = !turnLeftNext;  // Alternate for next time

    Serial.println("Avoidance maneuver complete. Resuming...");

    delay(800);  // Longer pause before resuming

  }

  else if (calculatedDistance == -1) {

    Serial.println(" | Sensor error - stopping");

    stopRobot();

    delay(150);  // Longer delay on error
  }

  delay(50);  // Slightly longer delay for smoother operation
}
