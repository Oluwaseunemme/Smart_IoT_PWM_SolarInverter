#define flame_pin 5
void setup() {
  // put your setup code here, to run once:
  pinMode(flame_pin, INPUT);
  Serial.begin(115200);
}
bool flame_detection(){
  bool flame= !digitalRead(flame_pin);
  return flame;
}
void loop() {
  // put your main code here, to run repeatedly:
  Serial.println(flame_detection());
  delay(300);
}
