// Pines L293D
const int ENA = 9;   // PWM
const int IN1 = 5;
const int IN2 = 4;

// Entradas
const int potPin = A0;
const int stopPin = 2;   // INT0
const int dirPin = 3;    // INT1

// Variables de control
volatile bool motorActivo = true;
volatile bool direccion = true;

// Variables para debounce
volatile unsigned long lastStopTime = 0;
volatile unsigned long lastDirTime = 0;

const int debounceDelay = 200; // ms

// Para detectar cambio de dirección
bool direccionAnterior = true;

// ISR STOP
void stopISR() {
  unsigned long currentTime = millis();
  if (currentTime - lastStopTime > debounceDelay) {
    motorActivo = !motorActivo;
    lastStopTime = currentTime;
  }
}

// ISR DIRECCIÓN
void dirISR() {
  unsigned long currentTime = millis();
  if (currentTime - lastDirTime > debounceDelay) {
    direccion = !direccion;
    lastDirTime = currentTime;
  }
}

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(stopPin, INPUT_PULLUP);
  pinMode(dirPin, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(stopPin), stopISR, FALLING);
  attachInterrupt(digitalPinToInterrupt(dirPin), dirISR, FALLING);

  Serial.begin(9600);
}

void loop() {
  int valorPot = analogRead(potPin);
  int velocidad = map(valorPot, 0, 1023, 0, 255);

  // Detectar cambio de dirección y hacerlo seguro
  if (direccion != direccionAnterior) {
    analogWrite(ENA, 0);   // Apagar motor
    delay(100);            // Pequeña pausa
    direccionAnterior = direccion;
  }

  if (motorActivo) {
    // Aplicar velocidad
    analogWrite(ENA, velocidad);

    // Control de dirección
    if (direccion) {
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
    } else {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
    }
  } else {
    analogWrite(ENA, 0); // Motor apagado
  }

  delay(50); // estabilidad general
}