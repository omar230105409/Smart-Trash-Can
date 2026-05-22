
#define BLYNK_TEMPLATE_ID "ADD YOUR TEMPLATE"
#define BLYNK_TEMPLATE_NAME "smart TrashCan"
#define BLYNK_AUTH_TOKEN "ADD_YOUR_KEY"

#include <ESP32Servo.h> 
#include <WiFi.h> 
#include <BlynkSimpleEsp32.h> 


#define PIN_SERVO 13
#define echoPin1 19
#define trigPin1 16
#define trigPin2 22
#define echoPin2 23
#define BUZZER   25

Servo MyServo;
BlynkTimer timer;
bool manualOpen;
char ssid[] = "ssid";
char pass[] = "pass";

long getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return -1;

  return duration * 0.0343 / 2;
}


BLYNK_WRITE(V0) {
  manualOpen = param.asInt();
}
void MainLoop() {
  long trashDistance = getDistance(trigPin1, echoPin1);
  delay(60);
  long personProximity = getDistance(trigPin2, echoPin2);

  if (trashDistance < 0) trashDistance = 50;
  trashDistance = constrain(trashDistance, 0, 50);

  float percentage = map(trashDistance, 50, 0, 0, 100);
  
  Blynk.virtualWrite(V1, percentage);
  
  
  if (percentage > 85) {
    digitalWrite(BUZZER, HIGH);
    Blynk.logEven("trash_is_almost_full","Trash can is almost full")
  } else {
    digitalWrite(BUZZER, LOW);
  }

  if (manualOpen || personProximity > 0 && personProximity < 10) {
    MyServo.write(180);
  } else {
    MyServo.write(0);
  }
}
void setup() {
  Serial.begin(115200);

  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(BUZZER, OUTPUT);

  MyServo.attach(PIN_SERVO);
  MyServo.write(0);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(5000L, MainLoop); 
}


void loop() {
  Blynk.run();
  timer.run();

}



