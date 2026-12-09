/*
Programa para encender varios LEDS alternativamente.

Tarea: 

O progarama vai encender primeiro solo os LEDS co pin número par
e a continuación os LEDS co número impar, unha vez encendidos todos 
iranse apagando de esquerda a dereita.

Para iniciar o programa terase que escribir a palabra "ON" e para apargar "OFF" o calquera outra

Autor: Juan Manuel Pouso Martínez
Data: 9/12/2026
*/

// 10 LEDs conectados del pin 12 al 7 (LED = 12, nLEDS = 6 -> pines 12, 11, 10 ..., 7)
#define LED 12
#define nLEDS 6

// Tempo en ms en el que encienden o apagan los LEDs
int tempo = 250;
String orden = "";

//Bucle que inicia a secuencia

void setup() {
  Serial.begin(9600);

  for (int i = LED; i > LED - nLEDS; i--) {
    pinMode(i, OUTPUT);
    digitalWrite(i, LOW);
    Serial.println(i);
  }
}

void encenderLucesNavidad() {
  // Encenden os pares de izquierda a derecha
  int j = LED;
  while (j > LED - nLEDS) {
    if (j % 2 == 0) {
      digitalWrite(j, HIGH);
      delay(tempo);
        }
    j--;
        }

  // Encenden os impares de derecha a izquierda
  int k = LED - nLEDS + 1;
  while (k <= LED) {
    if (k % 2 != 0) {
      digitalWrite(k, HIGH);
      delay(tempo);
         }
    k++;
         }

  // Apagar do 12 ao 7 unha vez encendidos todos
  for (int pin = 12; pin >= 7; pin--) {
    digitalWrite(pin, LOW);
    delay(tempo);
  }
}

void apagarLucesNavidad() {
  int l = LED;
  while (l > LED - nLEDS) {
    digitalWrite(l, LOW);
    l--;
  }
}

void loop() {
  if (Serial.available() > 0) {
    orden = Serial.readString();
    orden.trim();
  }
//Palabra para comenzar a secuencia
  if (orden == "ON") {
    encenderLucesNavidad();
  } else {
    apagarLucesNavidad();
  }
}