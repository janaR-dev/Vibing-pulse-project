#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "Jana r"; //wifi netwotk name
const char* password = "jguy5t783y8tyf"; //wifi password
const int VibrationSensor = 35; 
const int AirSensor = 33;        
const int SoundSensor = 32;      
const int RedLED = 19;   
const int BlueLED = 18;  
const int Buzzer = 22;   
const int Buzzer1 = 23; 

const char* scriptURL = "https://script.google.com/macros/s/AKfycbyc9OVIfWqvhmEkEkS9r7pezQsKaMnu6p5Rqo5144dxgDKXrVbTc20fsqpH50r413TKhQ/exec";

void setup() {
  Serial.begin(115200);

  pinMode(VibrationSensor, INPUT);
  pinMode(AirSensor, INPUT);   
  pinMode(SoundSensor, INPUT);
  pinMode(RedLED, OUTPUT); 
  pinMode(BlueLED, OUTPUT);
  pinMode(Buzzer, OUTPUT);
  pinMode(Buzzer1, OUTPUT);
  
  WiFi.begin(ssid, password);
  Serial.println("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Wi-Fi");
}

void loop() {
  
    int VsensorValue = analogRead(VibrationSensor);
    int AirValue = analogRead(AirSensor);
    int SoundValue = analogRead(SoundSensor);
   if (SoundValue > 80 ) { 
  Serial.println("Dengerous Level Of Noise!");
    digitalWrite(RedLED, HIGH);   //when the value of noise more than 100 dB the red led will turn on to give a flash warning
    digitalWrite(BlueLED, LOW);

   } else {
    digitalWrite(RedLED, LOW);   //when the value of noise is less than 100 dB the blue led will turn for safe level of noise
    digitalWrite(BlueLED, HIGH); 

   }

   if (VsensorValue > 500) {

   } else {
    digitalWrite(Buzzer, LOW);

   }

   if (AirValue > 1500) {
    digitalWrite(Buzzer1, HIGH); //if the hurmful dust is more than 50 pmm in the serounding the Buzzer will give a warning alert
   } else {
    digitalWrite(Buzzer1, LOW);
   }

   if (WiFi.status() == WL_CONNECTED) {
    // Read sensor values
  
    

    String url = String(scriptURL) + "?vibration=" + String(VsensorValue) + 
                 "&noise=" + String(SoundValue) + "&air_quality=" + String(AirValue);

    HTTPClient http;
    http.begin(url);
    int httpCode = http.GET();

    if (httpCode > 0) {
      Serial.println("Data sent to Google Sheets successfully.");
      Serial.println("Response code: " + String(httpCode));
      String payload = http.getString();
      Serial.println("Response: " + payload);
    } else {
      Serial.println("Error sending data: " + String(httpCode));
    }

    http.end(); 
   } else {
    Serial.println("Wi-Fi not connected.");
   }
   delay(30000);
}
