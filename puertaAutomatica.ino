/*
 * PUERTA AUTOMÁTICA CON SENSOR ULTRASÓNICO
 * Componentes:
 * - 1 Arduino UNO
 * - 2 Servomotores Futaba S3003
 * - 1 Sensor Ultrasónico HC-SR04
 * - 2 LEDs (rojo y verde)
 * - 2 Resistencias 330Ω
 * - 1 Protoboard
 */

#include <NewPing.h>
#include <Servo.h>

// Configuración del sensor ultrasónico
#define TRIGGER_PIN  7
#define ECHO_PIN     8
#define MAX_DISTANCE 400  // Distancia máxima en cm
NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

// Configuración de servomotores
Servo servo1;  // Puerta izquierda
Servo servo2;  // Puerta derecha

// Pines de conexión
const int SERVO1_PIN = 9;
const int SERVO2_PIN = 10;
const int LED_VERDE = 5;
const int LED_ROJO = 6;

// Variables de control
const int DISTANCIA_DETECCION = 10;  // Distancia en cm para detectar objeto
const unsigned long TIEMPO_ESPERA = 3000;  // 3 segundos en milisegundos
unsigned long tiempoSalida = 0;
bool puertasAbiertas = false;
bool objetoDetectado = false;
bool esperandoCierre = false;

// Posiciones de los servos (ajusta según tu instalación)
const int SERVO1_CERRADO = 0;    // Posición cerrada servo 1
const int SERVO1_ABIERTO = 180;   // Posición abierta servo 1
const int SERVO2_CERRADO = 0;  // Posición cerrada servo 2  
const int SERVO2_ABIERTO = 180;   // Posición abierta servo 2

void setup() {
  Serial.begin(9600);
  
  // Inicializar servomotores
  servo1.attach(SERVO1_PIN);
  delay(100);
  servo2.attach(SERVO2_PIN);
  delay(100);
   servo1.write(SERVO1_CERRADO);
  delay(500);
  servo2.write(SERVO2_CERRADO);
  delay(500);
  // Configurar pines de LEDs
  pinMode(LED_VERDE, OUTPUT);
  delay(500);
  pinMode(LED_ROJO, OUTPUT);
  delay(500);
  // Estado inicial: puertas cerradas
  cerrarPuertas();
  digitalWrite(LED_ROJO, HIGH);   // LED rojo encendido (cerrado)
  digitalWrite(LED_VERDE, LOW);   // LED verde apagado
  
  Serial.println("Sistema de puerta automática iniciado");
  Serial.println("Distancia de detección: " + String(DISTANCIA_DETECCION) + " cm");
  delay(1000);
}

void loop() {
  // Leer distancia del sensor
  int distancia = sonar.ping_cm();
  
  // Si no hay lectura válida, considerar que no hay objeto
  if (distancia == 0) {
    distancia = MAX_DISTANCE;
  }
  
  // Mostrar distancia en monitor serial (opcional)
  Serial.println("Distancia: " + String(distancia) + " cm");
  
  // Verificar si hay objeto dentro del rango
  if (distancia <= DISTANCIA_DETECCION) {
    objetoDetectado = true;
    esperandoCierre = false;
    
    // Si las puertas están cerradas, abrirlas
    if (!puertasAbiertas) {
      abrirPuertas();
      Serial.println("Objeto detectado - Abriendo puertas");
    }
  } else {
    // No hay objeto en rango
    if (objetoDetectado && puertasAbiertas) {
      // El objeto acaba de salir del rango
      if (!esperandoCierre) {
        tiempoSalida = millis();
        esperandoCierre = true;
        Serial.println("Objeto fuera de rango - Iniciando cuenta regresiva");
      }
    }
    objetoDetectado = false;
  }
  
  // Verificar si es tiempo de cerrar las puertas
  if (esperandoCierre && (millis() - tiempoSalida >= TIEMPO_ESPERA)) {
    cerrarPuertas();
    esperandoCierre = false;
    Serial.println("Cerrando puertas");
  }
  
  // Pequeña pausa para estabilidad
  delay(100);
}

void abrirPuertas() {
  Serial.println("Abriendo puertas...");
  
  // Mover servos gradualmente para apertura suave
  for (int pos1 = SERVO1_CERRADO, pos2 = SERVO2_CERRADO; 
       pos1 != SERVO1_ABIERTO; 
       pos1 += (SERVO1_ABIERTO > SERVO1_CERRADO ? 1 : -1),
       pos2 += (SERVO2_ABIERTO > SERVO2_CERRADO ? -1 : 1)) {
    
    servo1.write(pos1);
    servo2.write(pos2);
    delay(15);  // Velocidad de apertura
  }
  
  puertasAbiertas = true;
  digitalWrite(LED_VERDE, HIGH);  // LED verde encendido (abierto)
  digitalWrite(LED_ROJO, LOW);    // LED rojo apagado
}

void cerrarPuertas() {
  Serial.println("Cerrando puertas...");
  
  // Mover servos gradualmente para cierre suave
  for (int pos1 = SERVO1_ABIERTO, pos2 = SERVO2_ABIERTO; 
       pos1 != SERVO1_CERRADO; 
       pos1 += (SERVO1_CERRADO > SERVO1_ABIERTO ? 1 : -1),
       pos2 += (SERVO2_CERRADO > SERVO2_ABIERTO ? -1 : 1)) {
    
    servo1.write(pos1);
    servo2.write(pos2);
    delay(15);  // Velocidad de cierre
  }
  
  puertasAbiertas = false;
  digitalWrite(LED_ROJO, HIGH);   // LED rojo encendido (cerrado)
  digitalWrite(LED_VERDE, LOW);   // LED verde apagado
}