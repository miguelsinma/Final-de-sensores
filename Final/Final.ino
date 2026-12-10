#include <Servo.h>

  // Zumbador activo
  const int buzzerPin = 2;

  const int presenciaPin = 3;

  // Ultrasonidos
  const int echoPin = 4;
  const int triggerPin = 5;
  const float distUltraSonido = 10.0; // Aprox 10 cm, lo vamos viendo según montaje
  const float vSonido = 0.0343; // Constante de la velocidad del sonido
  const unsigned long delayMedidas = 100; // 100 ms apra que no explote
  const unsigned long esperaEcho = 2000; // Espera máxima del echo (distancai máxima ~ 35 cm) 
    unsigned long ultimaMedida = 0; // Momento de la última medida (ms)
  bool cocheDetectado = false; // Resultado de la última medida
  unsigned long duracion = 0; // Duración del pulso de eco en microsegundos
  float distancia = 0.0; // Distancia del objeto

  // Servo
  Servo servo;
  const int servoControlPin = 6;
  // Valores calibrados
  const int pulsoParado         = 1500; // Calibrado
  const int pulsoMinAntihorario = 1550; // No calibrado
  const int pulsoMaxAntihorario = 1700; // No creo que importe
  const int pulsoMinHorario     = 1454; // Calibrado
  const int pulsoMaxHorario     = 1280; // No creo que importe
  const unsigned long tiempoFiro = 100; // No calibrado
  
  // Leds
  const int ledVPin = 10;
  const int ledRPin = 11;

  // LDR
  const int ldrPin = A0;
  const int umbralLDR = 500; // Ivan luego prueba cuales son los valores para que el umbral cambie y ponle el valor que sea
  const int margenLDR = 50;  // Para que no bote
  bool dia = true;

  // Estado semaforo
  bool abiertoPeatones = true;

  // Cuenta atras
  unsigned long inicioCuenta = 0;
  bool cuentaActiva = false;

  // Duración de las fases de la cuenta atrás 
  const unsigned long faseLargaDia   = 30000; // Pitidos largos de día
  const unsigned long faseCortaDia   = 10000; // Pitidos cortos de día
  const unsigned long faseLargaNoche = 10000; // Pitidos largos de noche
  const unsigned long faseCortaNoche = 5000;  // Pitidos cortos de noche

  // Alarma
  const int pitidosLargos = 500;
  const int pitidosCortos = 250;


void setup() {
  // Set up del hardware:
  Serial.begin(9600);
  // Zumbador
  pinMode(buzzerPin, OUTPUT);
  // Sensor presencia
  pinMode(presenciaPin, INPUT);
    // Hay que inicializarlo (Espera de 1 minuto)
    Serial.println("Inicializando sensor");
    delay (60000);
    Serial.println("Sensor inicializado");
  // Ultrasonidos
  pinMode(echoPin, INPUT);
  pinMode(triggerPin, OUTPUT);
  // Leds
  pinMode(ledVPin, OUTPUT);
  pinMode(ledRPin, OUTPUT);
  // El LDR no tiene OUTPUT
  // Servo
  servo.attach(servoControlPin);
  servo.writeMicroseconds(pulsoParado);

  // Estado inicial (Peatones pueden curzar)
    // Led verde encendido, rojo apagado
    digitalWrite(ledVPin, HIGH);
    digitalWrite(ledRPin, LOW);
    // Barrera quieta (abajo)
    servo.writeMicroseconds(pulsoParado);
}

void loop() {
  //Comprobamos si es de día
  cantidadLuz();

  // Comprotamiento de dia 
    // Escenario inicial led verde on, sensor de ultrasonido on y preparado temporizador, si el ultrasonido detecta una distancia < a x metros se activa temporizador -> temporizador llega a tiempo necesario activa buzzer y parpadeo

    if (dia) {
      // Comportamiento de dia (Empieza abierto para peatones)

      if (abiertoPeatones){

        // Comprobamos si hay coches y si no hay marcha atras
        if (!cuentaActiva && hayCoche()){

          //Comenzamos la cuenta atrás
          iniciarCuenta();
        }

        // Si la cuenta ya esta iniciada no hay porque comprobar si hay coche
        if (cuentaActiva){
          // Ejecutamos la cuenta atras
          bool terminada = avanzarCuenta(faseLargaDia, faseCortaDia);
          
          // Si ha terminado apagamos el led y el zumbador y bajamos la barrera
          if (terminada){
            apagarAlarma();
            cuentaActiva = false;
            abiertoPeatones = bajarBarrera();
          }
        }

      } else {
        // Codigo barrera cerrada
        //Iniciamos cuenta atras para que se abra
        if (!cuentaActiva){
          iniciarCuenta();
        }

        //Si no hay coches y hay patones aceleramos la cuenta atras
        unsigned long t = millis() - inicioCuenta;
        if (cuentaActiva && t < faseLargaDia && !hayCoche() && hayPeatones()){
          inicioCuenta = millis() - faseLargaDia;
        }

        //Ejecutamos la cuenta atras
        if (t >= faseLargaDia + faseCortaDia){
          // Si hubiera coches hay que esperar a que se quiten para cambiar el estado
          if (!hayCoche()){
            volverAPeatones();
          } else {
            // Hacemos que el zumbador suene para avisar al vehículo de que pase
            digitalWrite(buzzerPin, HIGH);
          }


      }
    } else {
      // Comportamiento de noche 


      
    }
}

//Funciones Auxiliares 

void cantidadLuz(){
  int valorLDR = analogRead(ldrPin);
  if (dia && valorLDR < umbralLDR - margenLDR){ // Claude dice que le metamos un margen que es muy inestable nuestro sensor según los resultados que le mande de clase
    dia = false;
  } else if (!dia && valorLDR > umbralLDR + margenLDR){
    dia = true;
  }
}

float medirDistancia() {
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);

  duracion = pulseIn(echoPin, HIGH, esperaEcho); // Tiempo que echo está en HIGH
  if (duracion == 0) {
    return -1; // Si no hay echo entonces no hay objeto dentro del rango
  }
  return duracion * vSonido / 2; // Fórmula para pasarlo a cm
}

// Devuelve si hay coche, midiendo como mucho cada delayMedidas ms
bool hayCoche() {
  if (millis() - ultimaMedida >= delayMedidas) {
    ultimaMedida = millis();
    distancia = medirDistancia();
    // -1 no cuenta como coche
    cocheDetectado = (distancia > 0 && distancia <= distUltraSonido);
  }
  return cocheDetectado;
}

bool hayPeatones(){
  return digitalRead(presenciaPin) == HIGH;
}

void iniciarCuenta() {
  cuentaActiva = true;
  inicioCuenta = millis();
}

// Hace sonar la alarma según la fase y devuelve true cuando la cuenta ha terminado
bool avanzarCuenta(unsigned long faseLarga, unsigned long faseCorta) {
  unsigned long t = millis() - inicioCuenta;
  if (t < faseLarga) {
    activarAlarma(pitidosLargos, t);
    return false;
  }
  if (t < faseLarga + faseCorta) {
    activarAlarma(pitidosCortos, t - faseLarga);
    return false;
  }
  return true;
}

void activarAlarma(int latencia, unsigned long t) {
  //Parpadeo cada 500ms 
  bool parpadeo = (t / latencia) %2;
  digitalWrite(buzzerPin, parpadeo);
  digitalWrite(ledVPin, parpadeo);
}

void apagarAlarma(){
  digitalWrite(buzzerPin, LOW);
  digitalWrite(ledVPin, LOW); 
  digitalWrite(ledRPin, HIGH); //al apagar la alarma pasamos a tener el paso a peatones cerrado
}

bool bajarBarrera(){
  //Código del servo
  return true;
}

bool subirBarrera(){
  // Código del servo
  return false;
}

void volverAPeatones(){ 
  cuentaActiva = false;
  digitalWrite(buzzerPin, LOW);
  digitalWrite(ledVPin, HIGH);
  digitalWrite(ledRPin, LOW);
  abiertoPeatones = bajarBarrera();
}