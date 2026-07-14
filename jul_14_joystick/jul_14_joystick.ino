const int VRX_PIN = A0;
const int VRY_PIN = A1;
const int SW_PIN  = 2;
const int ledPins[] = {6,9,10,11};

void setup() {
  Serial.begin(9600);
  pinMode(SW_PIN, INPUT_PULLUP);
  for(int i = 0; i<4; i++){
    pinMode(ledPins[i], OUTPUT);
  }
}

void loop() {
  int xValue = analogRead(VRX_PIN);
  int yValue = analogRead(VRY_PIN);
  int xg = map(xValue, 498, 1023, 0, 255);
  int yg = map(yValue, 514, 1023, 0, 255);
  int b = abs(yValue - 514);
  int yb = map(b, 0, 514, 0, 255);
  int c = abs (xValue - 498);
  int yy = map(c, 0, 498, 0, 255);
  Serial.println("X = ");
  Serial.print(xValue);
  
  Serial.println(" | Y = ");
  Serial.print(yValue);
  
  
  
  if(xValue == 498 && yValue == 514){
    digitalWrite(6, LOW);
    digitalWrite(11, LOW);
    digitalWrite(9, LOW);
    digitalWrite(10, LOW);
  }
  if(xValue < 498 && yValue < 514){
    if(xValue > 0) {
      analogWrite(6, yy);
    }
    if(yValue > 0) {
      analogWrite(6, yb);
    }
    digitalWrite(11, LOW);
    digitalWrite(9, LOW);
    digitalWrite(10, LOW);
  }
  else if(xValue < 498 && yValue > 514){
    if(xValue > 0) {
      analogWrite(10, yy);
    }
    if(yValue < 1023) {
      analogWrite(10, yg);
    }
    
    digitalWrite(6, LOW);
    digitalWrite(9, LOW);
    digitalWrite(11, LOW);
  }
  else if(xValue > 498 && yValue> 514){
    if(xValue < 1023) {
      analogWrite(11, xg);
    }
    if(yValue < 1023) {
      analogWrite(11, yg);
    }
    digitalWrite(6, LOW);
    digitalWrite(9, LOW);
    digitalWrite(10, LOW);
  }
  else if(xValue > 498 && yValue < 514) {
    if(xValue < 1023) {
      analogWrite(9, xg);
    }
    if(yValue > 0) {
      analogWrite(9, yb);
    }
    digitalWrite(6, LOW);
    digitalWrite(11, LOW);
    digitalWrite(10, LOW);
  }
}
