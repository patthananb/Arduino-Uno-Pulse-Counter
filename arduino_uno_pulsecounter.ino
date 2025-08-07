volatile unsigned int pulse_count = 0;
volatile unsigned int count_to_print = 0;
volatile bool ready_to_print = false;

void setup() {
  Serial.begin(9600);

  // Setup encoder Phase A on pin 2
  pinMode(2, INPUT);
  attachInterrupt(digitalPinToInterrupt(2), countPulse, RISING);

  // Setup Timer1 for 100ms interval
  cli(); // Disable global interrupts

  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;

  // 16 MHz / 64 = 250,000 ticks/sec => 100ms = 25,000 ticks
  OCR1A = 24999;
  TCCR1B |= (1 << WGM12);               // CTC mode
  TCCR1B |= (1 << CS11) | (1 << CS10);  // Prescaler 64
  TIMSK1 |= (1 << OCIE1A);              // Enable Timer1 compare interrupt

  sei(); // Enable global interrupts
}

void loop() {
  if (ready_to_print) {
    Serial.print("Pulses in 100ms: ");
    Serial.println(count_to_print);
    ready_to_print = false;
  }
}

void countPulse() {
  pulse_count++;
}

ISR(TIMER1_COMPA_vect) {
  count_to_print = pulse_count;
  pulse_count = 0;
  ready_to_print = true;
}
