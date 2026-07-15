// Motor control pins
const int in1 = 7;
const int in2 = 6;
const int in3 = 5;
const int in4 = 4;
const int enA = 9;
const int enB = 10;

// Ultrasonic Sensor pins
const int trigPin = 11;
const int echoPin = 12;
const int distanceThreshold = 20; // cm

// Flame Sensor & Relay
const int flameSensorPin = 2;
const int relayPin = 8;

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(flameSensorPin, INPUT);
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH); // Relay OFF initially

  Serial.begin(9600);
}

void loop() {
  int flameStatus = digitalRead(flameSensorPin);

  if (flameStatus == LOW) {
    Serial.println("🔥 Fire detected! Activating fan.");
    stopMotors();
    digitalWrite(relayPin, LOW);  // Relay ON
    delay(5000);
    digitalWrite(relayPin, HIGH); // Relay OFF
  } else {
    digitalWrite(relayPin, HIGH);

    int distance = getDistance();
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    if (distance > 0 && distance < distanceThreshold) {
      // Obstacle detected
      Serial.println("🚧 Obstacle ahead! Avoiding...");

      stopMotors();
      delay(300);

      moveBackward();
      delay(600);
      stopMotors();
      delay(300);

      turnRight();
      delay(350);
      stopMotors();
      delay(300);

      // Check again
      distance = getDistance();
      if (distance > 0 && distance < distanceThreshold) {
        Serial.println("🔄 Still blocked. Turning left...");
        moveBackward();
        delay(400);
        turnLeft();
        delay(500);
        stopMotors();
        delay(300);
      }

      // Continue forward
      moveForward();
    } else if (distance >= distanceThreshold) {
      // Clear path
      Serial.println("✅ Path clear. Moving forward.");
      moveForward();
    }
  }

  delay(100); // Slight delay for sensor stability
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // 30 ms timeout

  if (duration == 0) return -1; // No echo detected

  int distance = duration * 0.034 / 2;
  return distance;
}

// Motor control functions
void moveForward() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enA, 180);
  analogWrite(enB, 180);
}

void moveBackward() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  analogWrite(enA, 180);
  analogWrite(enB, 180);
}

void turnRight() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  analogWrite(enA, 180);
  analogWrite(enB, 180);
}

void turnLeft() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enA, 180);
  analogWrite(enB, 180);
}

void stopMotors() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  analogWrite(enA, 0);
  analogWrite(enB, 0);
}