#include <SPI.h>
#include <Wire.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
//Canvas size

// Create display

#define ledpin 4
//Put your WiFi Credentials here
const char* ssid = "Emmes pixel";
const char* password = "Emmanuel282003#";

//URL Endpoint for the API
//String url_get= "https:..............";

// Replace with your location Credentials
HTTPClient http;

void setup() {
  Serial.begin(115200);
  pinMode(ledpin ,INPUT_PULLUP);
  Serial.begin(115200);

  // Setup LCD with backlight and initialize
  // We start by connecting to a WiFi network
  WiFi.begin(ssid,password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}
void post_update(String text){
   Serial.println("Post_info:"+text);
   DynamicJsonDocument doc2(2048); //doc2 object
   doc2["chat_id"]="707252389";
   doc2["text"]= text;
   String jsonString;//string to store text for post
   serializeJson(doc2, jsonString);//converting the stored json format info stored in doc2 to string for post
   http.begin("https://api.tel.............");
   http.addHeader("Content-Type", "application/json"); 

  // Send the request without specifying headers
  int httpResponseCode = http.POST(jsonString);
  if (httpResponseCode > 0) {
    Serial.print("HTTP request sent.....Response code: ");
    Serial.println(httpResponseCode);
  } else {
    Serial.print("Error on sending POST: ");
    Serial.println(httpResponseCode);
  }
}

void loop() {
  // put your main code here, to run repeatedly:
   post_update("LPG_is cool for now...");
   delay(5000);
}
