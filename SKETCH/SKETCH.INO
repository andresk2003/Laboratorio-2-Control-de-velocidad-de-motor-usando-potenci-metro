// Variables globales
volatile bool motorActivo = true;
volatile bool direccion = true;

// ADC
uint16_t adcValue = 0;

// ===== INTERRUPCIONES =====

// STOP -> INT0 (Pin 2)
ISR(INT0_vect) {
  motorActivo = !motorActivo;
}

// DIRECCIÓN -> INT1 (Pin 3)
ISR(INT1_vect) {
  direccion = !direccion;
}

// ===== CONFIGURACIÓN =====

void setup() {

  // ---- PWM (Timer1 - Pin 9) ----
  DDRB |= (1 << DDB1); // Pin 9 salida

  TCCR1A |= (1 << COM1A1) | (1 << WGM10);
  TCCR1B |= (1 << WGM12) | (1 << CS11); // prescaler 8

  // ---- DIRECCIÓN (Pin 5 y Pin 4) ----
  DDRD |= (1 << DDD5) | (1 << DDD4); // 👈 CAMBIO AQUÍ

  // ---- ADC (A0) ----
  ADMUX = 0;
  ADMUX |= (1 << REFS0); // AVcc
  ADCSRA = 0;
  ADCSRA |= (1 << ADEN);
  ADCSRA |= (1 << ADPS2) | (1 << ADPS1); // prescaler 64

  // ---- INTERRUPCIONES ----
  EICRA |= (1 << ISC01); // INT0 FALLING
  EICRA |= (1 << ISC11); // INT1 FALLING

  EIMSK |= (1 << INT0) | (1 << INT1);

  // ---- PULL-UP internos ----
  PORTD |= (1 << PORTD2) | (1 << PORTD3);

  sei(); // habilitar interrupciones
}

// ===== LOOP =====

void loop() {

  // Iniciar conversión ADC
  ADCSRA |= (1 << ADSC);

  while (ADCSRA & (1 << ADSC)); // esperar

  adcValue = ADC;

  uint8_t pwm = adcValue >> 2;

  if (motorActivo) {

    OCR1A = pwm;

    if (direccion) {
      PORTD |= (1 << PORTD5);   // IN1 HIGH (PIN 5) 👈 CAMBIO
      PORTD &= ~(1 << PORTD4);  // IN2 LOW
    } else {
      PORTD &= ~(1 << PORTD5);
      PORTD |= (1 << PORTD4);
    }

  } else {
    OCR1A = 0;
  }
}