#define IN1 9
#define IN2 8
#define IN3 6
#define IN4 5
#define ENA 3
#define ENB 10 

#define SENSOR_ESQUERDO A0
#define SENSOR_DIREITO A1

#define trigPin 11
#define echoPin 12

#define VELOCIDADE 150 

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(SENSOR_ESQUERDO, INPUT);
  pinMode(SENSOR_DIREITO, INPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);
}

void loop() {
  long distancia = lerDistancia();
  Serial.print("Distância: ");
  Serial.print(distancia);
  Serial.println(" cm");

  if (distancia < 15) {
    pararMotores();
    return; 
  }

  int leituraEsquerdo = digitalRead(SENSOR_ESQUERDO);
  int leituraDireito = digitalRead(SENSOR_DIREITO);

  Serial.print("Esquerdo: ");
  Serial.print(leituraEsquerdo);
  Serial.print(" | Direito: ");
  Serial.println(leituraDireito);

  if (leituraEsquerdo == LOW && leituraDireito == LOW) {
    moverFrente();
  } else if (leituraEsquerdo == HIGH && leituraDireito == LOW) {
    virarEsquerda();
  } else if (leituraEsquerdo == LOW && leituraDireito == HIGH) {
    virarDireita();
  } else {
    pararMotores();
  }
}

long lerDistancia() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duracao = pulseIn(echoPin, HIGH);
  long distancia = duracao * 0.034 / 2;
  return distancia;
}

void moverFrente() {
  analogWrite(ENA, VELOCIDADE);
  analogWrite(ENB, VELOCIDADE);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void virarEsquerda() {
  analogWrite(ENA, VELOCIDADE);
  analogWrite(ENB, VELOCIDADE);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void virarDireita() {
  analogWrite(ENA, VELOCIDADE);
  analogWrite(ENB, VELOCIDADE);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void pararMotores() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}