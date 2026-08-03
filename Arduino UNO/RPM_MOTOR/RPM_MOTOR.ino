const int pinEncoderA = 2;  // Canal A del encoder (interrupción)
const int pinIN3 = 7;
const int pinIN4 = 8;
const int pinENB = 9;

volatile long conteoPulsos = 0;
unsigned long tiempoAnterior = 0;
const int pulsosPorVuelta = 11;
const float relacionReduccion = 27.0;  

void contarPulso() {
  conteoPulsos++;
}

void setup() {
  Serial.begin(115200);
  
  pinMode(pinEncoderA, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(pinEncoderA), contarPulso, RISING);
  
  pinMode(pinIN3, OUTPUT);
  pinMode(pinIN4, OUTPUT);
  pinMode(pinENB, OUTPUT);
  
  // Motor girando a velocidad fija para esta prueba
  digitalWrite(pinIN3, HIGH);
  digitalWrite(pinIN4, LOW);
  analogWrite(pinENB, 200);
}

void loop() {
  unsigned long tiempoActual = millis();
  
  if (tiempoActual - tiempoAnterior >= 1000) {  // Cada 1 segundo
    noInterrupts();
    long pulsos = conteoPulsos;
    conteoPulsos = 0;
    interrupts();
    
    float rpmMotor = (pulsos / (float)pulsosPorVuelta) * 60.0;
    float rpmSalida = rpmMotor /relacionReduccion;

   Serial.print("RPM motor: ");
    Serial.print(rpmMotor);
    Serial.print(" | RPM salida (disco): ");
    Serial.println(rpmSalida);
    
    tiempoAnterior = tiempoActual;
  }
}