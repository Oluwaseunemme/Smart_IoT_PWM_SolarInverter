#define gas_pin 34
String LPG_type="";
void setup() {
  // put your setup code here, to run once:
 Serial.begin(9600);
 analogReadResolution(10);
}
float get_LPG(){
  float info=analogRead(gas_pin);
  return info;
}
void loop() {
 Serial.println(String(get_LPG())+"PPM");
 delay(300);

}
