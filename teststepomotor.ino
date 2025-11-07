
int step =  3;
int dir = 4;

int joy = A3;

void setup() {

  pinMode(step, OUTPUT);
  pinMode(dir, OUTPUT);

}

void loop() {

  int val = analogRead(joy);
  
  if (val < 512){
    digitalWrite(dir, HIGH);
  }
  else{
    digitalWrite(dir, LOW);
  }

  int velocidad = map(abs(joy - 512), 0, 512, 2000, 100);

  digitalWrite(step, HIGH);
  delayMicroseconds(velocidad);
  digitalWrite(step, LOW);
  delayMicroseconds(velocidad);
}
