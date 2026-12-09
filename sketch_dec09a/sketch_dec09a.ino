#include <Servo.h>

  const int BUZZER_PIN = 2;
  const int PRESENCIA_PIN = 3;
  const int ECHO_PIN = 4;
  const int TRIGGER_PIN = 5;
  const int SERVO_PIN = 6;
  const int LEDV_PIN = 10;
  const int LEDR_PIN = 11;
  const int LDR_PIN = A0;

  Servo servo;
  




void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(PRESENCIA_PIN, INº  PUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(TRIGGER_PIN, OUTPUT);
  pinMode(LEDV_PIN, OUTPUT);
  pinMode(LEDR_PIN, OUTPUT);
  pinMode(LDR_PIN, OUTPUT);
  servo.attach(SERVO_PIN);
}

void loop() {
  // put your main code here, to run repeatedly:
  //Flujo de comportamiento Día/Noche
  // Comprotamiento de dia 
    // Escenario inicial led verde on, sensor de ultrasonido on y preparado temporizador, si el ultrasonido detecta una distancia < a x metros se activa temporizador -> temporizador llega a tiempo necesario activa buzzer y parpadeo
    

}
