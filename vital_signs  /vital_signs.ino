#include <Wire.h>
#include "MAX30105.h"
#include "spo2_algorithm.h"
#include "heartRate.h"

#include <OneWire.h>
#include <DallasTemperature.h>
#include <WiFi.h>
#include <HTTPClient.h>

#include "secrets.h"


//koniguracja DS18B20
#define DS_PIN 10
OneWire oneWire(DS_PIN);              //obiekt protokołu OneWire
DallasTemperature sensors(&oneWire);  //obiekt czujnika temperatury

unsigned long lastTempRequest = 0;    
float tempC = 0;                      //zmienna temperatury

//koniguracja MAX30102
MAX30105 particleSensor;              //obiekt czujnika max30102

//bufor danych podczerwieni, czerwieni i rozmiar bufora
uint32_t irBuffer[100];
uint32_t redBuffer[100];
int bufferLen = 100;

int32_t spo2;
int8_t validSPO2;                     //flaga czy SpO2 jest poprawne

int32_t heartRate;
int8_t validHeartRate;                //flaga czy tętno jest poprawne

//koniguracja ThingSpeak IoT
const char* ssid = "WIFI_SSID";      //dane sieci Wi-Fi
const char* password = "WIFI_PASS";

const char* thingSpeakAddress = "http://api.thingspeak.com/update";
const char* writeAPIKey = "TS_API_KEY";      //klucz API kanału ThingSpeak
unsigned long lastThingSpeakUpdate = 0;
const unsigned long tsInterval = 15000; // wysylanie co 15 sekund

//funkcja odpowiedzialna za wysyłanie danych do platformy ThingSpeak
void sendToThingSpeak(float temp, int hr, int spo2) {
  if(WiFi.status() != WL_CONNECTED) {
    Serial.println("Brak polaczenia WiFi, probuje polaczyc...");
    WiFi.begin(ssid, password);       //próbuj połączyć
    unsigned long start = millis();
    while(WiFi.status() != WL_CONNECTED && millis()-start < 10000) {    //czekaj maksymalnie 10 sekund
      delay(500);
      Serial.print(".");
    }
    Serial.println();
    if(WiFi.status() != WL_CONNECTED) {
      Serial.println("Nie udalo sie polaczyc do WiFi");                 //w razie niepowodzenia zakończ funkcję
      return;
    }
  }

  //budowanie URL z danymi pomiarowymi
  HTTPClient http;
  String url = String(thingSpeakAddress) + "?api_key=" + writeAPIKey
               + "&field1=" + String(temp,2)
               + "&field2=" + (validHeartRate ? String(hr) : "0")
               + "&field3=" + (validSPO2 ? String(spo2) : "0");

  http.begin(url);
  int httpResponseCode = http.GET();
  if(httpResponseCode>0){
    Serial.print("ThingSpeak response: ");
    Serial.println(httpResponseCode);
  } else {
    Serial.print("Blad wysylki do ThingSpeak: ");
    Serial.println(httpResponseCode);
  }
  http.end();
}


void setup() {
  Serial.begin(115200);
  delay(500);

  Wire.begin(8, 9);   // SDA=8, SCL=9 (I2C)

  //max30102
  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("Blad MAX30102!");
    while (1);
  }

  particleSensor.setup();
  particleSensor.setPulseAmplitudeRed(36);      //jasność diody czerwonej
  particleSensor.setPulseAmplitudeIR(36);       //jasność diody IR

  //ds18b20
  sensors.begin();
  sensors.setWaitForConversion(false); 
  sensors.requestTemperatures();      //rozpocznij pierwszy pomiar
  lastTempRequest = millis();         //zapisz czas

  Serial.println("System uruchomiony: HR / SpO2 / temperatura");
}

//pętla główna
void loop() {

  //temperatura
  if (millis() - lastTempRequest >= 750) {        //czy minęło 720ms
    tempC = sensors.getTempCByIndex(0);           //pobierz wynik
    sensors.requestTemperatures();                //rozpocznij nowy pomiar
    lastTempRequest = millis();                   //zaktualizuj czas
  }

  //max30102
  for (int i = 0; i < bufferLen; i++) {         //próbki
    while (!particleSensor.available()) {       //czekaj na nowe dane
      particleSensor.check();
    }

    redBuffer[i] = particleSensor.getRed();     //zapisz wartość czerwonej
    irBuffer[i] = particleSensor.getIR();       //zapisz wartość IR
    particleSensor.nextSample();                //następna próbka
  }

  maxim_heart_rate_and_oxygen_saturation(
    irBuffer, bufferLen,                        //dane diody IR
    redBuffer,                                  //dane diody czerwonej
    &spo2, &validSPO2,                          //SpO2 - wynik
    &heartRate, &validHeartRate                 //tętno - wynik
  );

  //wyświetlenie wyników
  Serial.print("Temp[C]: ");
  Serial.print(tempC);

  Serial.print(" | HR[bpm]: ");
  if (validHeartRate) Serial.print(heartRate);
  else Serial.print("brak");

  Serial.print(" | SpO2[%]: ");
  if (validSPO2) Serial.print(spo2);
  else Serial.print("brak");

  Serial.println();

  //przesył do ThingSpeak co 15s
  if(millis() - lastThingSpeakUpdate > tsInterval){
    sendToThingSpeak(tempC, heartRate, spo2);
    lastThingSpeakUpdate = millis();
  }

  delay(50);
}
