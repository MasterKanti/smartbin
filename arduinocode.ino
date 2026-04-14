#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Servo.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int rainPin = 2;
const int irPin = 3;
const int proxPin = 4;
const int servoPin = 9;
const int IN1 = 7;
const int IN2 = 8;
const int ENA = 10;

Servo flapServo;
bool oledFound = false;

void setup() {
  Serial.begin(9600);
  
  // Use INPUT_PULLUP to keep the signal stable
  pinMode(rainPin, INPUT_PULLUP); 
  pinMode(irPin, INPUT_PULLUP);
  pinMode(proxPin, INPUT_PULLUP);
  
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  if(display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    oledFound = true;
    display.clearDisplay();
    display.setTextColor(WHITE);
  }
  
  flapServo.attach(servoPin);
  flapServo.write(0); 
  Serial.println("--- SYSTEM ONLINE ---");
}

void loop() {
  if (digitalRead(irPin) == LOW) {
    Serial.println("\n[!] OBJECT DETECTED");
    delay(1500); 

    int metalCount = 0;
    int wetCount = 0;
    
    // Check sensors 10 times for accuracy
   // 1. Scan sensors 10 times
    for(int i = 0; i < 10; i++) {
      if(digitalRead(proxPin) ==  LOW) metalCount++; // High = Metal
      if(digitalRead(rainPin) == HIGH) wetCount++;   // Low = Wet
      delay(20);
    }

    // 2. Apply your specific logic:
    
    // IF METALCOUNT IS HIGH -> METAL
    if (metalCount > 5) {
      Serial.println("FINAL RESULT: METAL");
      runSortingProcess("METAL", 800); 
    } 
    // IF METAL IS LOW AND WET IS HIGH -> DRY
    else if (wetCount >  5 && metalCount < 5) { 
      // (If wetCount is NOT high, it means the sensor is sending HIGH/Dry)
      Serial.println("FINAL RESULT: WET");
      runSortingProcess("WET", 0); 
    } 
    // IF METAL IS LOW AND WET IS LOW -> WET
    else {
      Serial.println("FINAL RESULT: DRY");
      runSortingProcess("DRY", 1600); 
    }
    // else {
    //   Serial.println("FINAL RESULT: DRY");
    //   runSortingProcess("DRY", 0); 
    // }
  }
}

// THIS IS THE FUNCTION THAT WAS MISSING OR MISPLACED
void runSortingProcess(String type, int moveTime) {
  if(oledFound) {
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(0, 20);
    display.println(type);
    display.display();
  }
  
  // 1. Move Motor Forward
  if (moveTime > 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(ENA, HIGH);
    delay(moveTime);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }

  delay(500);

  // 2. Open/Close Flap
  flapServo.write(90); 
  delay(2000); 
  flapServo.write(0);  
  delay(500);

  // 3. Move Motor Backward to Home
  if (moveTime > 0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(ENA, HIGH);
    delay(moveTime + 100); 
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(ENA, LOW);
  }
}