// Define LED pin
const int ledPin1 = 5;  // You can use almost any GPIO
const int ledPin2 = 18;
// Define LEDC parameters  // Use channel 0-15
const int freq = 50;      // PWM frequency (Hz)
const int resolution = 8;   // 8-bit resolution (0-255)

void setup() {
  // Configure LEDC
  //(ledChannel, freq, resolution);
  // Attach channel to GPIO pin
  ledcAttach(ledPin1, freq, resolution);
  ledcAttach(ledPin2, freq, resolution);
  Serial.begin(115200);
}

int duty =0;
void loop() {
  // Fade LED brightness up and down
    //duty==255? duty=0 :duty+=5;
    //Serial.println(duty);
    ledcWrite(ledPin1,127);
    ledcWrite(ledPin2,127);
    delay(100);
    
}