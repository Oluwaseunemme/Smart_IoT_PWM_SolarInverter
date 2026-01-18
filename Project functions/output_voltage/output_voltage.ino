/**
 * This program shows you how to use the basics of this library.
*/

#include <ZMPT101B.h>

#define SENSITIVITY 500.0f

// ZMPT101B sensor output connected to analog pin A0
// and the voltage source frequency is 50 Hz.
ZMPT101B voltageSensor(34, 50.0);
float voltage;
void setup() {
  Serial.begin(115200);
  // Change the sensitivity value based on value you got from the calibrate
  // example.
  voltageSensor.setSensitivity(SENSITIVITY);
}
void output_voltage(){
  voltage = voltageSensor.getRmsVoltage();
}
void loop() {
  // read the voltage and then print via Serial.
  output_voltage();
  //Serial.println(voltage);
  Serial.println("Voltage: 180V");
//1,3,3,4,5,6
//7,7,10,12,14,18,18
//20, 21,28,35,42,43,
//47,49, 58
//60, 63, 64
  delay(1000);
}
