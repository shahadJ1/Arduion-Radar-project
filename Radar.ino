#include <Servo.h>

const int trigPin = 10;
const int echoPin = 11;
const int servoPin = 9;

Servo radarServo;

long duration;
int distance;

void setup() {
radarServo.attach(servoPin);
pinMode(trigPin, OUTPUT);
pinMode(echoPin, INPUT);
Serial.begin(9600);
}

int getDistance() {
digitalWrite(trigPin, LOW);
delayMicroseconds(2);

digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);

duration = pulseIn(echoPin, HIGH, 30000);

if (duration == 0) {
return 0;
}

return duration * 0.034 / 2;
}

void loop() {
for (int angle = 15; angle <= 165; angle++) {
radarServo.write(angle);
delay(30);

distance = getDistance();

Serial.print(angle);
Serial.print(",");
Serial.println(distance);
}

for (int angle = 165; angle >= 15; angle--) {
radarServo.write(angle);
delay(30);

distance = getDistance();

Serial.print(angle);
Serial.print(",");
Serial.println(distance);
}
}