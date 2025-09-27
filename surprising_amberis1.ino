#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

int soilPin = A0;
int lightPin = A1;
int redPin = 6, greenPin = 9, bluePin = 10;

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);  // For debugging
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

void setMood(String mood, int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Plant Mood:");
  lcd.setCursor(0, 1);
  lcd.print(mood);
}

void loop() {
  int soil = analogRead(soilPin);   // Reads soil moisture
  int light = analogRead(lightPin); // Reads light intensity

  // Debugging output
  Serial.print("Soil: ");
  Serial.print(soil);
  Serial.print(" | Light: ");
  Serial.println(light);

  // Mood logic
  if (soil < 300 && light < 300) {
    setMood("Cold & Thirsty", 0, 0, 255); // Blue
  } 
  else if (soil < 300 && light >= 300) {
    setMood("Water me!", 255, 0, 0);      // Red
  } 
  else if (soil >= 300 && light < 300) {
    setMood("I'm sleepy", 128, 0, 128);   // Purple
  } 
  else {
    setMood("I feel great!", 0, 255, 0);  // Green
  }

  delay(1000); // Delay between checks
}
