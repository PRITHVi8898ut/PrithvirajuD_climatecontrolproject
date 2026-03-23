#define TEMP_PIN A0
#define MOTOR_PIN 9

float temperature, prevTemp = 0;
int pwmValue;

void setup() {
  Serial.begin(9600);
  pinMode(MOTOR_PIN, OUTPUT);
}

void loop() {
  int sensorValue = analogRead(TEMP_PIN);

  float voltage = sensorValue * (5.0 / 1023.0);

  temperature = (voltage - 0.5) * 100;

  if (temperature < 27) {
    pwmValue = 0;
  } 
  else if (temperature >= 40) {
    pwmValue = 255;
  } 
  else {
    pwmValue = (temperature - 27) * (255.0 / 13.0);
  }

  if (temperature - prevTemp > 2) {
    pwmValue += 20;
  }

 
  if (temperature > 45) {
    pwmValue = 255;
    Serial.println("WARNING: OVERHEAT!");
  }

  pwmValue = constrain(pwmValue, 0, 255);

  analogWrite(MOTOR_PIN, pwmValue);

  Serial.print("Temp: ");
  Serial.print(temperature);
  Serial.print("C, PWM: ");
  Serial.println(pwmValue);

  prevTemp = temperature;

  delay(500);
}