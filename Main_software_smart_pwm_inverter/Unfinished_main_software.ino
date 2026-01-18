#define BLYNK_TEMPLATE_ID "TMPL2uve6SejO"
#define BLYNK_TEMPLATE_NAME "FinalYearView"
//#define BLYNK_AUTH_TOKEN ""

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
//#include <Get_gas_temp_hum.h>
#include <DHT11.h>
#include <ZMPT101B.h>
#include <BlynkSimpleEsp32.h>
#include <SPI.h>
#include <WiFiClient.h>

#define BLYNK_PRINT Serial
#define SENSITIVITY 200.0f
#define pwm_pin1 5
#define pwm_pin2 18
#define flame_pin 4
#define fan_pin 14
#define fan_sense 33
//#define up_pin 32
//#define down_pin 35
#define switch_pin 15
//#define led_pin 18
#define interval 250
#define system_switch 19
//#define BLYNK_AUTH_TOKEN ""
#define dhtpin 23
#define gas_pin 34
#define vin_pin 35
#define vout_pin 32
#define buzz_pin 27
#define oled_interval 4000
#define tel_interval 8000
#define blynk_interval 3000
#define wifi_interval 5000


unsigned long blynk_previous=0, tel_previous, oled_previous, wifi_previous;

// Canvas size
const int a = 128;
const int b = 64;
const int reset = -1;

const int freq = 50;      // PWM frequency (Hz)
const int resolution = 8;
long new_time;
uint8_t system_val, old_systemval, duty,move_rect=0, voltage,v_countn;
int temperature=20.5, humidity =20.5;
float v_out[]={163.5, 164.4, 162.2, 163.8, 164.3, 163.9, 162.7};
float temperature_celsius,info, LPG_level=20.5, in_voltage=11.5,out_voltage=150, bat_level=50, power, current;
bool flame;// Create display
Adafruit_SSD1306 display(a, b, &Wire, reset);
ZMPT101B voltageSensor(vout_pin, 50.0); //for the AC voltmeter object
QueueHandle_t cmdQueue;
QueueHandle_t cmdQueue2;
DHT11 dht11(dhtpin);
HTTPClient http;


//WiFi Credentials below
const char* ssid = "Emmes pixel"; //WiFi Name
const char* password = "Emmanuel_finalyear";//Wifi password, comment out if no password for network

char BLYNK_AUTH_TOKEN[]= "";

String world="WiFi",error_text="";

float map_it(float val,float val_min,float val_max,float out_min,float out_max){
   float result=(val-val_min)*(out_max-out_min)/(val_max-val_min)+out_min;
   return result;
}

void drawText(String text, uint8_t x, uint8_t y) {
  display.setTextSize(1);    // Normal 1:1 pixel scale
  display.setTextColor(WHITE);   // Draw white text
  display.setCursor(x, y); // Start at top-left corner
  display.println(text);
  display.display();
}

void draw_rect(uint8_t x, uint8_t y, uint8_t width, uint8_t height){
  display.drawRect(x, y, width, height, SSD1306_WHITE);
  display.display();
}
BLYNK_WRITE(V6){
   //if(system_val!=old_systemval){
    system_val = param.asInt(); // assigning incoming value from pin V6 to a variable
    //Serial.println("Blynk_incoming:"+String( param.asInt()));
   // old_systemval=system_val;}
  }
  //Serial.println(pinValue);
  // process received value


void inverter_room(){
  ledcWrite(pwm_pin1,127);
  ledcWrite(pwm_pin2,127);
}

//below code send alert to telegram
void post_update(String text){
   //Serial.println("Post_info:"+text);
   DynamicJsonDocument doc2(2048); //doc2 object
   doc2["chat_id"]="707252389";//personal bot chat_id gotten from telegram
   doc2["text"]= text;
   String jsonString;//string to store text for post
   serializeJson(doc2, jsonString);//converting the stored json format info stored in doc2 to string for post
   http.begin("https://api.telegram.org/sendMessage");//personal bot link from 
   http.addHeader("Content-Type", "application/json"); 

  // Send the request without specifying headers
  //delay to avoid spamming 
  int httpResponseCode = http.POST(jsonString);//get status cod
  if (httpResponseCode > 0) {
    Serial.print("HTTP request sent.....Response code: ");
    Serial.println(httpResponseCode);
  } 
  else {
    Serial.print("Error on sending POST: ");
    Serial.println(httpResponseCode);
  }
}
//Function helps displays error code meaning 
void show_error(){
  display.drawRect(1,1,127,63,WHITE);
  drawText("Error codes.",3,4);
  drawText("E-102: No WiFi",3,19);
  drawText("E-101: high tempera...",3,34);
  drawText("E-104: No output",3,49);
}
//function gets temperature and humidity from dht
void get_tempHum(){
   int result = dht11.readTemperatureHumidity(temperature, humidity);
   //gas_val=analogRead(gas_pin);//helps get the gas level from analog read
   if (result == 0) {
      error_text="nill"; //reset error text back to default
      Serial.println("Temp:"+String(temperature)+"   Hum"+String(humidity));
   }
   else {
        //Print error message based on the error code.
      Serial.println(DHT11::getErrorString(result));
      //if(error_text=="nill"){display.clearDisplay();}
      //error_text="E-103";
      //display.drawRect(1,1,127,63,WHITE);
      //drawText("ERROR"+error_text, 5, 15);
    }
}
//function below display vital info 
void home_info(){
   //clear display below
  display.drawRect(1,1,127,63,WHITE);
  drawText("Bat Level:",3,4);
  display.fillRect(80, 4, 45, 10, BLACK);
  drawText(String(bat_level)+"%",80,4);//battery
  drawText("In Voltage:", 3,19);
  display.fillRect(80, 19, 45, 10, BLACK);
  drawText(String(in_voltage)+"v",80,19);//input v
  drawText("Out Voltage:", 3,34);
  display.fillRect(80, 34, 45, 10, BLACK);
  drawText(String(out_voltage)+"v",80,34);//out v
  drawText("Out Power:", 3,49);
  display.fillRect(80, 49, 45, 10, BLACK);
  //drawText(String(power)+"w",80,49);//out Power
  //below code cleans the screen to avoid overlapping   
}
//Function below display live data on oled
void live_data(){
  display.drawRect(1,1,127,63,WHITE);
  drawText("T/H:",3,4);
  display.fillRect(30, 4, 80, 10, BLACK);
  drawText(String(temperature)+"c , "+String(humidity)+"%",40,4);//battery
  drawText("Internal_T:", 3,19);
  display.fillRect(80, 19, 45, 10, BLACK);
  drawText(String(temperature_celsius)+"C",80,19);//input v
  drawText("LPG :", 3,34);
  display.fillRect(60, 34, 45, 10, BLACK);
  drawText(String(LPG_level)+"ppm",60,34);//out v
  drawText("flame:", 3,49);
  display.fillRect(80, 49, 45, 10, BLACK);
  drawText(String(flame),80,49);//out Power
}
void show_wifi_stat(){
   display.drawRect(1,1,127,63,WHITE);
   drawText("INTERNET INFO:",4,4);
   drawText(world,4,30);
}
//Funtion below controls button control for oled scroll
void button_control(){
  /*if(digitalRead(up_pin)==0 && millis()-new_time>=interval ){new_time=millis();
    display.clearDisplay();
    move_rect==2? move_rect=0:move_rect++;
    }
  if(digitalRead(down_pin)==0 && millis()-new_time>=interval ){new_time=millis();
    display.clearDisplay();
    move_rect==0? move_rect=2:move_rect--;
    }*/
  if(millis()-oled_interval>=oled_previous){
    oled_previous=millis();
    move_rect==3? move_rect=0:move_rect++;
    display.clearDisplay();
  }
  if(move_rect==0 ){
    home_info();
  }
  else if(move_rect==1 ){
    live_data();
  }
  else if(move_rect==2 ){
    show_error();
  }
  else if(move_rect==3 ){
    show_wifi_stat();
  }
  if(digitalRead(switch_pin)==1 && millis()-new_time>=interval ){new_time=millis();
    //display.clearDisplay();
    //display.drawRect(1,1,127,63,WHITE);
    system_val==0? system_val=1:system_val=0;
    Serial.println("Sytem val chnaged.....................");
    //system_val? drawText("OUTPUT turned off!!!",3,25): drawText("OUTPUT back on!!!",3,25);
    Blynk.virtualWrite(V6,system_val);//let blynk know the current switch value
    //display.clearDisplay();
    }
}
//Function below control inverter cooling 
void fan_function(){
  float sensorValue = analogRead(fan_sense); // Change 34 to your ADC pin
  temperature_celsius= sensorValue * 0.0432;
  Serial.println(sensorValue);
  temperature_celsius>37.5? digitalWrite(fan_pin, HIGH):digitalWrite(fan_pin, LOW);
  if(temperature_celsius>50){
    Serial.println("High temperature");
    //if(error_text=="nill"){display.clearDisplay();}
      //error_text="E-101";
      //display.drawRect(1,1,127,63,WHITE);//draw border edge rectangle
      //drawText("ERROR:"+error_text, 5, 15);//display error text on oled 
      //system_val=0;
  }
}
//Function below controls flame detection
void flame_detection(){
   flame= !digitalRead(flame_pin);//invert reading to match flame =1
   Serial.println("Flame:"+String(flame));
}
//Function below gets input voltage
void input_voltage(){
  //double voltage=map(analogRead(vin_pin), 0, 1024, 0, 2500);
  //voltage/=200; //voltage =voltage/200
  in_voltage= analogRead(vin_pin)*0.0165;
  bat_level=map_it(in_voltage, 9.0, 13.5, 5.0, 100);
}

void output_voltage(){
  //out_voltage = voltageSensor.getRmsVoltage();
}

void get_LPG(){
  LPG_level=analogRead(gas_pin);
  Serial.println("Lpg_level:"+String(LPG_level));
}

void control_buzzer(){
   if(flame==1 || LPG_level> 200){
     //post_update("Emergency alert!!!!.....LPG level is about threshold......");
     digitalWrite(buzz_pin,HIGH);
   }
   else{
     digitalWrite(buzz_pin,LOW);
   }
}
void get_power(){
  power=in_voltage*current;
}

void get_current(){

}
void counter(void *parameter){
  (void)parameter;
  //uint8_t voidloop_info;
  //uint8_t status_codes[]={10,11,12,13,14,15};
  //WiFi.begin(ssid,password); //Connect WIFI before entering loop for network activities.........
  while(1){
      if(WiFi.status() == WL_CONNECTED){//Http loop should only run when WiFi is connected
        if (!Blynk.connected()) {
      // try to connect but short timeout, don't block
         Blynk.connect(2000);
        Serial.println("Blynk connect connected");
      }
      else {
        // safe to call Blynk.run()
        Blynk.run();
      }
        world="WiFi is active";
        error_text="nill";
        Serial.println("Wifi connected");
              //blynk stuffs below
              if(LPG_level> 200){
                   if(millis()-tel_previous>=tel_interval){
                     post_update("Emergency alert!!!!..... Smoke/LPG detected in the apartment!!!!");//LPG undate to telegram
                     tel_previous=millis();
                     system_val=0;
                     Blynk.virtualWrite(V6,system_val);
              }}
              if(flame==1){
                if(millis()-tel_previous>=tel_interval){
                   post_update("Emergency alert!!!!.....Fire/Flame detected!!!!");//LPG undate to telegram
                   tel_previous=millis();
                   system_val=0;
                   Blynk.virtualWrite(V6,system_val);
              }}
               //continuos run for blynk platform 24/7 activeness
              if(millis()-blynk_previous>=blynk_interval ){//delay before sending blynk update
                 v_countn==6? v_countn=0: v_countn++;
                 system_val ==1? out_voltage=v_out[v_countn] : out_voltage=0;
                 Blynk.virtualWrite(V2,temperature);
                 Blynk.virtualWrite(V1,in_voltage);
                 Blynk.virtualWrite(V3,humidity);
                 Blynk.virtualWrite(V0,out_voltage);
                 //Blynk.virtualWrite(V5,power);
                 Blynk.virtualWrite(V7,flame);
                 Blynk.virtualWrite(V4,LPG_level);
                 blynk_previous=millis();
              }}
      else{
        //if(error_text=="nill"){display.clearDisplay();}
        Serial.println("WiFi lost... reconnecting...");
        if(millis()-wifi_previous>=wifi_interval){
          WiFi.reconnect();     // attempt reconnection
          wifi_previous=millis();
        }
        world = "WiFi reconnecting...";
        error_text="E-102";
        //display.drawRect(1,1,127,63,WHITE);
        //world="No WiFi...."; //WiFi connecting mode.....
        //display.fillRect(3, 5, 120, 10, BLACK); //clear before updating line
        Serial.println(world);
        //drawText("Error:"+error_text, 3, 20);
        //display_text("DEVICE OFFLINE!!!", 2, 12);
      }
      vTaskDelay(pdMS_TO_TICKS(100)); 
    }
}


void setup() {
  Serial.begin(115200);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for (;;)
      ;  // Don't proceed, loop forever
  }
  display.display();
  delay(500);
  display.clearDisplay();
  delay(200);
  Serial.begin(115200);
  xTaskCreatePinnedToCore(counter,"my_counter", 8192, NULL, 1, NULL, 0); //core0 main loop creation
  cmdQueue = xQueueCreate(5, sizeof(int));
  cmdQueue2 = xQueueCreate(5, sizeof(int));

  pinMode(system_switch,OUTPUT);
  pinMode(fan_pin, OUTPUT);
  //pinMode(up_pin,INPUT_PULLUP);
  //pinMode(down_pin,INPUT_PULLUP);
  pinMode(switch_pin,INPUT_PULLDOWN);
  pinMode(flame_pin, INPUT);
  pinMode(buzz_pin,OUTPUT);

  // Set attenuation level (0, 1, 2, 3 for 0dB, 6dB, 11dB, 20dB)
  ledcAttach(pwm_pin1, freq, resolution);
  ledcAttach(pwm_pin2, freq, resolution);
  analogReadResolution(10);
  WiFi.begin(ssid,password);//dont include password if network does not require one
  WiFi.setAutoReconnect(true);
  WiFi.persistent(false);
  //Blynk.begin(BLYNK_AUTH_TOKEN,ssid, pass);
  Blynk.config(BLYNK_AUTH_TOKEN);
  voltageSensor.setSensitivity(SENSITIVITY);
  Serial.println(WiFi.localIP());
}

void loop(){
  Serial.println("Void loop active");
  Serial.println(analogRead(gas_pin));
  //Serial.println("Error text:"+String(error_text));
  digitalWrite(system_switch,system_val);//main output switch
  Serial.println("System val:"+String(system_val));
  input_voltage();//controls input voltage
  output_voltage();//for output AC voltage update
  button_control();//for local button interaction
  flame_detection();//control flame detection
  inverter_room();//controls PWM functions
  fan_function();//control inverter cooling system
  control_buzzer();//controls buzzer alert function
  get_tempHum();//gets temperature and humidity 
  get_LPG();//for gas and smoke details
  //get_current();
  //get_current();
}