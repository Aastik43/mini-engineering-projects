#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128,64,&Wire,-1);



void setup() {
  Serial.begin(115200);
  pinMode(25, OUTPUT);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  display.clearDisplay();
  display.setCursor(0,0);
  //read pin 34 (GPIO34)
  float vOut = (analogReadMilliVolts(34)/1000.0);
  if(vOut <= 0.160){
    display.println("Continous!");
    digitalWrite(25, HIGH);
  }
  else if (vOut >= 3.130){
    display.println("Open/Out of range");
    digitalWrite(25,LOW);
  }
  else{
    digitalWrite(25,LOW);
    if(vOut <= 1.723){
    vOut = 1.01185 * vOut - 0.03342;
    }
    else{
      vOut = 1.04606 * vOut - 0.09236;
    }
    const float vIn = 3.35;
    const float r1 = 0.99;
    float r2 = (vOut * r1)/(vIn-vOut);
    display.println(String(r2) + " kOhm ");
  }
  display.display();
  delay(500);
}
