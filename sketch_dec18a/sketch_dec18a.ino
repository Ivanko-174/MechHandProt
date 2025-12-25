#include <Servo.h>

Servo servo1;
Servo servo2;
Servo servo3;

Talkie voice;

const int buzzerPin = 5; // Пин к которому подключен баззер
const int buttonPin = 2; // Пин кнопки

bool isPressed = false;

void setup() {
  Serial.begin(9600); // Инициализируем последовательный порт

  servo1.attach(6);
  servo2.attach(9);
  servo3.attach(11);

  pinMode(buttonPin, INPUT); 

  pinMode(buzzerPin, OUTPUT);
  //playMelody();
  
}



void loop() {
  int sensorValue = analogRead(A4); // Считываем значение с потенциометра
  Serial.print("Значение потенциометра: ");
  Serial.println(sensorValue); // Выводим значение в монитор

  int potent = analogRead(4);
  potent = map(potent, 0, 1023, 0, 180);
  int potent2 = analogRead(3);
  potent2 = map(potent2, 0, 1023, 0, 180);
  servo1.write(potent);
  servo2.write(potent);
  servo3.write(potent2);
  delay(10);


  bool currentButtonState = (digitalRead(buttonPin) == LOW);

  if (currentButtonState && !isPressed) {
    // Этот блок выполнится только в момент нажатия
    delay(50);
    if (potent > 650 & potent2 > 650)
    {
      tone(buzzerPin, 1200, 100); delay(120);
      tone(buzzerPin, 800, 130); delay(120);
      isPressed = true; // кнопка нажата
    }
    if (potent < 150 & potent2 < 150)
    {
      tone(buzzerPin, 1200, 100); delay(90);
      tone(buzzerPin, 800, 105); delay(120);
      tone(buzzerPin, 500, 200); delay(120);
      isPressed = true; // кнопка нажата
    }
  }

  if (!currentButtonState && isPressed) {
    // сброс
    isPressed = false;
    delay(500); // антидребезг
  }
}
