#include <Arduino.h>

const uint8_t GATE_PIN = 9;          // Пин D9 с аппаратным ШИМ (~)
const uint32_t STEP_INTERVAL = 15;   // Интервал шага в миллисекундах

uint32_t previousMillis = 0;
int16_t pwmValue = 0;                // Текущее значение ШИМ (0..255)
int8_t stepDirection = 1;            // Направление: +1 (открываем) или -1 (закрываем)

void setup() {
  pinMode(GATE_PIN, OUTPUT);
  Serial.begin(115200);              // Не забудьте выставить 115200 в Мониторе порта
  Serial.println(F("Start MOSFET PWM test..."));
}

void loop() {
  uint32_t currentMillis = millis();

  // Выполняем шаг строго каждые 15 мс, не замораживая процессор
  if (currentMillis - previousMillis >= STEP_INTERVAL) {
    previousMillis = currentMillis;

    analogWrite(GATE_PIN, pwmValue);

    // Выводим в Монитор порта примерное эквивалентное напряжение на пине
    float avgVoltage = (pwmValue / 255.0) * 5.0;
    Serial.print(F("PWM: "));
    Serial.print(pwmValue);
    Serial.print(F(" | Avg Gate Voltage: "));
    Serial.print(avgVoltage, 2);
    Serial.println(F(" V"));

    // Меняем значение и разворачиваем направление на границах
    pwmValue += stepDirection;
    if (pwmValue >= 255) {
      pwmValue = 255;
      stepDirection = -1;
    } else if (pwmValue <= 0) {
      pwmValue = 0;
      stepDirection = 1;
    }
  }
}