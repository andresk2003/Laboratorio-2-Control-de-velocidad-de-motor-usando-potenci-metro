// ── Pines L293D ─────────────────────────────────────────────
const int ENA = 9;   // PWM velocidad
const int IN1 = 5;
const int IN2 = 4;

// ── Entradas ─────────────────────────────────────────────────
const int potPin  = A0;
const int stopPin = 2;   // INT0
const int dirPin  = 3;   // INT1

// ── LEDs de estado ───────────────────────────────────────────
const int ledStop = 6;   // Rojo  — motor activo/inactivo
const int ledDir  = 7;   // Azul  — dirección actual
const int ledPot  = 10;  // Amarillo — intensidad = valor pot (PWM)

// ── Variables de control ──────────────────────────────────────
volatile bool motorActivo = true;
volatile bool direccion   = true;

// ── Debounce ──────────────────────────────────────────────────
volatile unsigned long lastStopTime = 0;
volatile unsigned long lastDirTime  = 0;
const int debounceDelay = 200;  // ms

bool direccionAnterior = true;

// ── ISR STOP ──────────────────────────────────────────────────
void stopISR() {
  unsigned long t = millis();
  if (t - lastStopTime > debounceDelay) {
    motorActivo  = !motorActivo;
    lastStopTime = t;
  }
}

// ── ISR DIRECCIÓN ─────────────────────────────────────────────
void dirISR() {
  unsigned long t = millis();
  if (t - lastDirTime > debounceDelay) {
    direccion   = !direccion;
    lastDirTime = t;
  }
}

// ── SETUP ─────────────────────────────────────────────────────
void setup() {
  // Motor driver
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  // Pulsadores con pull-up interno
  pinMode(stopPin, INPUT_PULLUP);
  pinMode(dirPin,  INPUT_PULLUP);

  // LEDs de estado
  pinMode(ledStop, OUTPUT);
  pinMode(ledDir,  OUTPUT);
  pinMode(ledPot,  OUTPUT);

  // Interrupciones externas
  attachInterrupt(digitalPinToInterrupt(stopPin), stopISR, FALLING);
  attachInterrupt(digitalPinToInterrupt(dirPin),  dirISR,  FALLING);

  Serial.begin(9600);
}

// ── LOOP ──────────────────────────────────────────────────────
void loop() {

  // ── 1. Leer potenciómetro ────────────────────────────────
  int valorPot  = analogRead(potPin);          // 0–1023
  int velocidad = map(valorPot, 0, 1023, 0, 255);

  // LED amarillo: intensidad proporcional al valor del potenciómetro
  analogWrite(ledPot, velocidad);

  // Log por serial (voltaje aproximado)
  float voltaje = valorPot * (5.0 / 1023.0);
  Serial.print("Pot: "); Serial.print(voltaje, 2);
  Serial.print("V  |  Vel: "); Serial.println(velocidad);

  // ── 2. LED estado motor (stop) ───────────────────────────
  // Encendido = motor activo, apagado = motor detenido
  digitalWrite(ledStop, motorActivo ? HIGH : LOW);

  // ── 3. LED dirección ─────────────────────────────────────
  // Encendido = sentido 1, apagado = sentido 2
  digitalWrite(ledDir, direccion ? HIGH : LOW);

  // ── 4. Pausa de seguridad al cambiar dirección ───────────
  if (direccion != direccionAnterior) {
    analogWrite(ENA, 0);
    delay(100);
    direccionAnterior = direccion;
  }

  // ── 5. Control del motor ─────────────────────────────────
  if (motorActivo) {
    analogWrite(ENA, velocidad);

    if (direccion) {
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
    } else {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
    }
  } else {
    analogWrite(ENA, 0);  // Motor apagado
  }

  delay(50);
}