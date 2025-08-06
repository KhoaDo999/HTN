#include <Arduino.h>
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <AdafruitIO.h>
#include "thingProperties.h"

#define IO_USERNAME  "rashaumon0810"
#define IO_KEY       "aio_LyRa07tJBPrEdYcbny9BnnAcwdfR"

#define WIFI_SSID "MP" 
#define WIFI_PASS "123456789"  

#include <AdafruitIO_WiFi.h>
AdafruitIO_WiFi io(IO_USERNAME, IO_KEY, WIFI_SSID, WIFI_PASS); 
AdafruitIO_Feed *LED = io.feed("LED");
AdafruitIO_Feed *TEMPERATURE = io.feed("TEMPERATURE");
AdafruitIO_Feed *HUMIDITY = io.feed("HUMIDITY");
AdafruitIO_Feed *mode = io.feed("mode");
AdafruitIO_Feed *mode1 = io.feed("mode1");

#define dht_pin 4
#define dht_type DHT22
#define led 19
#define btnon 17
#define btnoff 16
#define buzzer 15
#define ledalarm 5
#define fan 33
#define EPSILON 0.01

float a;
bool o, check;

DHT dht(dht_pin, dht_type);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void handleMessage(AdafruitIO_Data *data) { 
  Serial.println(data->toPinLevel());
  digitalWrite(led, data->toPinLevel());
}

void handlemodeMessage(AdafruitIO_Data *data){
  a = data->toFloat();
  Serial.println(a);
}

void handlemode1Message(AdafruitIO_Data *data){
  o = data->toPinLevel();
}

void setup() {
  Serial.begin(115200);  
  dht.begin();  
  pinMode(led, OUTPUT);
  pinMode(btnon, INPUT_PULLUP);
  pinMode(btnoff, INPUT_PULLUP);
  pinMode(ledalarm, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(fan, OUTPUT);
  io.connect();
  LED->get(); 
  LED->onMessage(handleMessage);

  mode->get();
  mode->onMessage(handlemodeMessage);

  mode1->get();
  mode1->onMessage(handlemode1Message);

  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
  lcd.init();
  lcd.backlight();
}

void loop(){
  ArduinoCloud.update();
  float humid = dht.readHumidity();
  float temp = dht.readTemperature();
  //float temp = 60;
  tEMP = temp;
  hUMID = humid;
  mODE = o;
  lcd.setCursor(0, 0);
  lcd.print("Nhiet do: ");
  lcd.print(temp);
  lcd.setCursor(0, 1);
  lcd.print("Do am: ");
  lcd.print(humid);

  static unsigned long lastSendTime = 0;
  unsigned long currentTime = millis();
  if (currentTime - lastSendTime >= 15000) {
  TEMPERATURE->save(temp);
  HUMIDITY->save(humid);
  lastSendTime = currentTime;
  }

  if (digitalRead(btnon) == 0){
    digitalWrite(led, HIGH);
    LED->save(HIGH);
  }
  else if (digitalRead(btnoff) == 0){
    digitalWrite(led, LOW);
    LED->save(LOW);
  }

  if(digitalRead(led) == HIGH){
    check = 1;
  }
  else if(digitalRead(led) == LOW){
    check = 0;
  }
  lED = check;
  if (temp >= 50){
    tone(buzzer, 50, 256);
    mode1->save(HIGH);

    digitalWrite(ledalarm, HIGH);
  }
  else if (temp <50){
    noTone(buzzer);
    digitalWrite(fan, LOW);
    digitalWrite(ledalarm, LOW);
  }

  if(o == 1){
    if (abs(temp - a) > EPSILON){
      digitalWrite(fan, HIGH);
    } else {
      digitalWrite(fan, LOW);
    }
  }
  else{
    digitalWrite(fan, LOW);
  }
  io.run();
}

void onLEDChange()  {
  digitalWrite(led, lED);
  check = digitalRead(led);
  LED->save(check);
  
}

void onTEMPChange(){}

void onHUMIDChange(){}

void onMODEChange(){
  o = mODE;
  mode1->save(o);
}

