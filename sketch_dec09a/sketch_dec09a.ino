#include <Servo.h>

  const int BUZZER_PIN = 2;
  const int PRESENCIA_PIN = 3;
  const int ECHO_PIN = 4;
  const int TRIGGER_PIN = 5;
  const int SERVO_PIN = 6;
  const int LEDV_PIN = 10;
  const int LEDR_PIN = 11;
  const int LDR_PIN = A0;
  const int UMBRAL = 500; //Ivan luego prueba cuales son los valores para que el umbral cambie y ponle el valor que sea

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
    int valorLDR = analogRead(LDR_PIN);
    bool dia= valorLDR > UMBRAL;
    if (dia) {
      //Comportamiento de dia
      digitalWrite(LEDV_PIN,  HIGH);
    } else {
      //Comportamiento de noche 


      
    }
}


//Funciones Auxiliares 
float medirDisancia() {
  digitalWrite(TRIGGER_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);

  long duracion = pulseIn(ECHO_PIN, HIGH, 30000); //Tiempo que está leyendo 
  return duracion * 0.034/2; //formula para pasarlo a cm
}

void activarAlarma() {
  //Parpadeo cada 250ms 
  bool parpadeo = (milis() / 250) %2;
  digitalWrite(BUZZER_PIN, parpadeo);
  digitalWrite(LEDV_PIN, parpadeo);
}

void apagarAlarma(){
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LEDV_PIN, LOW); 
  digitalWrite(LEDR, HIGH); //al apagar la alarma pasamos a tener el paso a peatones cerrado
}
