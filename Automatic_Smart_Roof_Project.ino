/*
 * 
 *    Rain Drop Sensor
 *    Date : 07-10-2023
 *    
 */

int sensorState;             // the current reading from sensor
int lastSensorState = LOW;   // the previous reading from sensor
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;

void setup()
{
  Serial.begin(9600);
  pinMode(4, INPUT); // rain sensor output pin connected
  pinMode(3, OUTPUT); // led pin
  pinMode(6, OUTPUT); // motor
  pinMode(7, OUTPUT); // motor

  //Stop Motor
  digitalWrite(6, LOW);
  digitalWrite(7, LOW);
  
}
void loop()
{
  int val = digitalRead(4); // rain sensor output pin connected
  Serial.println(val); // see the value in serial mpnitor in Arduino IDE

  // If the Sensor value changed
  if (val != lastSensorState) {
    // reset the debouncing timer
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    // if the sensor state has changed:
    if (val != sensorState) {
      sensorState = val;
      // only rotate motor forward if sensorState is HIGH
      if (sensorState == HIGH) {
        digitalWrite(7, HIGH);
        digitalWrite(6, LOW);
        digitalWrite(3, HIGH);
        delay(1500);
      }
      // only rotate motor reverse if sensorState is LOW
      else if ( sensorState == LOW) {
        digitalWrite(7, LOW);
        digitalWrite(6, HIGH);
        digitalWrite(3, LOW);
        delay(1500);
      }
    }
  }
  //Stop Motor
  digitalWrite(6, LOW);
  digitalWrite(7, LOW);
  // save the reading. Next time through the loop, it'll be the lastSensorState:
  lastSensorState = val;
}
