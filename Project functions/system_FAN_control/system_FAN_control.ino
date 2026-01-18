#define fan_pin 5
#define fan_sense 33//thermistors is directly connected to ground while 5k to vcc 3.3
float temperature_celsius=0;
void setup() {
  Serial.begin(115200);
  pinMode(fan_pin, OUTPUT);
  // Set attenuation level (0, 1, 2, 3 for 0dB, 6dB, 11dB, 20dB)
  analogReadResolution(10); // Set resolution to 12 bits
  //analogSetAttenuation(ADC_11db); // Set attenuation to 11 dB
}
void fan_function(){
  float sensorValue = analogRead(fan_sense); // Change 34 to your ADC pin
  temperature_celsius= sensorValue * 0.0432;
  Serial.println("Temperature:"+String(temperature_celsius));
  Serial.println(sensorValue);
  temperature_celsius>33? digitalWrite(fan_pin, HIGH):digitalWrite(fan_pin, LOW);
  delay(300);
  if(temperature_celsius>40){
      //error_text="E-101";
      //display.drawRect(1,1,127,63,WHITE);
      //drawText("ERROR"+error_text, 5, 15);
      //system_val=0;
  }
}
void loop() {
  fan_function();
}
