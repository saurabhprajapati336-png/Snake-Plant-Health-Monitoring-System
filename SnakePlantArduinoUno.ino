#include <DHT.h>
#include <LiquidCrystal.h>

#define DHTPIN 2
#define DHTTYPE DHT22
#define SOIL_PIN A0
#define RELAY_PIN 7

DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal lcd(12,11,5,4,3,2);

void setup() {

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  lcd.begin(16,2);
  dht.begin();

  lcd.print("Plant Monitor");
  delay(2000);
  lcd.clear();
}

void loop() {

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  
  int soilValue = analogRead(SOIL_PIN);

  lcd.setCursor(0,0);
  lcd.print("T:");
  lcd.print(temperature);
  lcd.print(" H:");
  lcd.print(humidity);

  lcd.setCursor(0,1);
  lcd.print("Soil:");
  lcd.print(soilValue);

  if(soilValue < 500)  // dry soil
  {
    digitalWrite(RELAY_PIN,HIGH); // pump ON
  }
  else
  {
    digitalWrite(RELAY_PIN,LOW); // pump OFF
  }

  delay(2000);
}