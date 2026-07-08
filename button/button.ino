#define ledPin1 3
#define ledPin2 5
#define ledPin3 6
#define buttonPin1 10
int buttonState = 0; 
void setup() {
  pinMode(ledPin1, OUTPUT);
  pinMode(buttonPin1, INPUT);
  Serial.begin(9600);
  Serial.println("Start Blink");
}

void loop() {
  
  buttonState = digitalRead(buttonPin1);
  if (buttonState == LOW) {
    fade(3);
    delay(500);
    digitalWrite(ledPin1, LOW);
    
  } 
  else {
    digitalWrite(ledPin1, LOW);
  }
}



void fade(int pinNumber) {
  for(int b = 0; b <= 255; b++){
    analogWrite(pinNumber, b);
    delay(50);
  }
  for(int b = 255; b>=0; b--){
    analogWrite(pinNumber, b);
    delay(50);
  }
    
}