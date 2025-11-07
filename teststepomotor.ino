int step =  3;
int dir = 4;

int joy = A3;

void setup() {
  Serial.begin(9600);
  pinMode(step, OUTPUT);
  pinMode(dir, OUTPUT);

}

const int centro_x = 507;

void loop() {
  int val = analogRead(joy);
  int velocidad = abs(val - centro_x);
  Serial.print(val);Serial.print(" "); Serial.print(velocidad);
  if (velocidad > 5){
    int direccion = 0;
    if (val < centro_x){
      digitalWrite(dir, HIGH);
      direccion = 1;
    }
    else{
      digitalWrite(dir, LOW);
      direccion = -1;
    }

    if (direccion == 1)
    {
      velocidad = map(velocidad, 0,507, 0, 512);
    }
    else{
      velocidad = map(velocidad, 0,516, 0, 512);
    }
    
    int tiempo_espera = 1000 / (1.0 + velocidad);
    Serial.print(" ");Serial.print(tiempo_espera);

    //int velocidad = map(abs(val - 512), 0, 512, 2000, 100);

    digitalWrite(step, HIGH);
    delayMicroseconds(100);
    digitalWrite(step, LOW);
    delay(tiempo_espera);
  }
  Serial.println();
  
  //delayMicroseconds(velocidad);
}
