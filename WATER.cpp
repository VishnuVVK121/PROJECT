#define BLYNK_TEMPLATE_ID "TMPL3B8boOuBu"
#define BLYNK_TEMPLATE_NAME "WATER LEVER"
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "MOTO";
char pass[] = "12321123";
#define trig D5
#define echo D6
#define buzzer D7
long duration;
int distance;
void setup() {
  Serial.begin(9600);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(buzzer, OUTPUT);
  Blynk.begin(auth, ssid, pass);
}
void loop() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  duration = pulseIn(echo, HIGH);
  distance = duration * 0.034 / 2;
  Blynk.virtualWrite(V1, distance);
  if (distance < 10) {
    digitalWrite(buzzer, HIGH);
    Blynk.notify("Water Level High");
  } else if (distance > 30) {
    digitalWrite(buzzer, HIGH);
    Blynk.notify("Water Level Low");
  } else {
    digitalWrite(buzzer, LOW);
  }
  delay(1000);
}
