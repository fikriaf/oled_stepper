#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Stepper.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int stepsPerRevolution = 2048;
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);

String inputString = "";

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("❌ OLED gagal dijalankan."));
    while (true);
  }
  display.clearDisplay();
  display.display();

  myStepper.setSpeed(10);
}

void loop() {
  
}

void serialEvent() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    if (inChar == '\n') {
      inputString.trim();
      if (inputString.startsWith("R")) {
        int steps = inputString.substring(1).toInt();
        displayText("Rotasi Kanan [" + String(steps) + "]");
        myStepper.step(steps);
        deactivateStepper();
        displayText("Rotasi Kanan Sukses");
      } else if (inputString.startsWith("L")) {
        int steps = inputString.substring(1).toInt();
        displayText("Rotasi Kiri [-" + String(steps) + "]");
        myStepper.step(-steps);
        deactivateStepper();
        displayText("Rotasi Kiri Sukses");
      } else {
        displayText(inputString);
        delay(1000);
      }
      inputString = "";
    } else {
      inputString += inChar;
    }
  }
}

void displayText(String text) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(text);
  display.display();
}

void deactivateStepper() {
  digitalWrite(8, LOW);
  digitalWrite(9, LOW);
  digitalWrite(10, LOW);
  digitalWrite(11, LOW);
}
