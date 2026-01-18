#define vin_pin 35
void setup() {
  // put your setup code here, to run once:
analogReadResolution(10);
//analogSetPinAttenuation(pin, ADC_11db);
Serial.begin(9600);
}

double input_voltage(){
  double voltage=map(analogRead(vin_pin), 0, 1024, 0, 2500);
  voltage/=200;
  return voltage;
}

void loop() {
  // put your main code here, to run repeatedly:
 Serial.println("Voltage:"+String(input_voltage())+"V");
 Serial.println("ADC value: "+String(analogRead(vin_pin)));
 Serial.println("new_vout:"+String(analogRead(vin_pin)*0.0164));
 delay(300);
}
