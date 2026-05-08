#define LED1 25
#define LED2 26
#define POT1 34
#define POT2 35
#define BTN_MODO 32
#define BTN_SISTEMA 33

volatile bool sistema = 1;
volatile int modo = 1;
volatile bool flag = 0;

hw_timer_t *timer = NULL;

int adc1, pwm;
int adc2, tiempo;
int cont = 0;
bool estado2 = 0;

void IRAM_ATTR onTimer() {
  flag = 1;
}

void IRAM_ATTR cambioModo() {
  modo++;
  if (modo > 2) modo = 1;
}

void IRAM_ATTR onOff() {
  sistema = !sistema;
}

void setup() {
  Serial.begin(115200);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);

  pinMode(BTN_MODO, INPUT_PULLUP);
  pinMode(BTN_SISTEMA, INPUT_PULLUP);

  attachInterrupt(BTN_MODO, cambioModo, FALLING);
  attachInterrupt(BTN_SISTEMA, onOff, FALLING);

  timer = timerBegin(1000000);
  timerAttachInterrupt(timer, &onTimer);
  timerAlarm(timer, 1000, true, 0);
}

void loop() {

  if (!sistema) {
    analogWrite(LED1, 0);
    digitalWrite(LED2, 0);
    Serial.println("SISTEMA DESACTIVADO");
    return;
  }

  if (modo == 1) {
    digitalWrite(LED2, 0);

    adc1 = analogRead(POT1);
    pwm = map(adc1, 0, 4095, 0, 255);

    analogWrite(LED1, pwm);

    Serial.print("Modo 1 / ADC: ");
    Serial.print(adc1);
    Serial.print(" / PWM: ");
    Serial.println(pwm);
  }

  if (modo == 2) {
    analogWrite(LED1, 0);

    adc2 = analogRead(POT2);
    tiempo = map(adc2, 0, 4095, 50, 1000);

    if (flag) {
      flag = 0;
      cont++;

      if (cont >= tiempo) {
        cont = 0;
        estado2 = !estado2;
        digitalWrite(LED2, estado2);
      }
    }

    Serial.print("Modo 2 / ADC: ");
    Serial.print(adc2);
    Serial.print(" / T: ");
    Serial.println(tiempo);
  }
}
