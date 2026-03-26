int vibr = 15;
int vibvalue;
int Buzzer = 2;
void setup() {
  // put your setup code here, to run once:
  pinMode(Buzzer, OUTPUT);
  pinMode(vibr, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  vibvalue = analogRead(vibr);
  Serial.print("vibvalue= ");
  Serial.println(vibvalue);
  delay(1000);

  if (vibvalue > 340) {
    digitalWrite(Buzzer, HIGH);
    delay(4000);
  } 
  else {
    digitalWrite(Buzzer, LOW);
  }
}
