#include <Servo.h>

struct S{ 
  Servo servo;
  int s_pin;
  int j_pin;
  int s_min;
  int s_centro;
  int s_max;
  float s_suav;
  int j_centro;
};

const int s_n = 4;
const int j_medidas = 50;
const int  j_lecturas = 3;
const int j_zona = 60;
const float suav = 0.70;
bool calibrado = false;

S servos[s_n] ={
  {Servo(), 9, A0, 0, 90, 180, 90.0, 512},
  {Servo(), 10, A1, 0, 90, 180, 90.0, 512},
  {Servo(), 11, A2, 0, 90, 180, 90.0, 512},
  {Servo(), 12, A2, 0, 90, 180, 90.0, 512}
};

void calibrar(){

  for (int s = 0; s < s_n; s++){
    long sum = 0;

    for (int i = 0; i < j_medidas; i++){
      sum += analogRead(servos[s].j_pin);
      delay(10);
    }

    servos[s].j_centro = sum / j_medidas;

    if (servos[s].j_centro < 485 || servos[s].j_centro > 539){
      servos[s].j_centro = 512;
    }

    calibrado = true; 
  }
}

int j_val(int j_pin){
  long sum = 0;

  for (int i = 0; i < j_lecturas; i++){
    sum += analogRead(j_pin);
    delay(1);
  }

  return sum / j_lecturas; 
}

float curva (float input){
  return pow(input , 1.4);
}

int s_posicion(int s_n , int j_val) {
  int diff = j_val - servos[s_n].j_centro;
  if (abs(diff) <= j_zona){
    return servos[s_n].s_centro;
  }

  float signo = (diff > 0) ? 1.00 : -1.0; 
  float diff_a = abs(diff) - j_zona;

  float j_r1 = 1023.0 - j_zona - servos[s_n].j_centro;
  float j_r2 = servos[s_n].j_centro - j_zona;
  float j_rango = min(j_r1, j_r2);

  float fraccion = diff_a / j_rango;
  fraccion = constrain(fraccion, 0.0, 1.0);
  fraccion = curva(fraccion);

  int s_rango;
  int posicion;

  if (signo > 0){
    s_rango = servos[s_n].s_max - servos[s_n].s_centro;
    posicion = servos[s_n].s_centro + (int)(fraccion * s_rango);
  } 
  else{
    s_rango = servos[s_n].s_centro - servos[s_n].s_min;
    posicion = servos[s_n].s_centro - (int)(fraccion * s_rango);
  }

  return constrain(posicion, servos[s_n].s_min, servos[s_n].s_max);
}

void mover(int s_n, int posicion){
  servos[s_n].s_suav = servos[s_n].s_suav * suav + posicion * (1.0 - suav);
  servos[s_n].servo.write((int)servos[s_n].s_suav);
}

void setup() {

  for (int i = 0; i < s_n; i++){
    servos[i].servo.attach(servos[i].s_pin, 600, 2400);
    servos[i].servo.write(servos[i].s_centro);
    servos[i].s_suav = servos[i].s_centro;
  }

}

void loop() {
  
  if (!calibrado){
    calibrar();
    return;
  }

  for(int i = 0; i < s_n; i++){
    int j_real = j_val(servos[i].j_pin);
    int posicion = s_posicion(i, j_real);
    mover(i, posicion);

  }

}
