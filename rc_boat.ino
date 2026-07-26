#include <SoftwareSerial.h>
#include <DHT.h>

SoftwareSerial BT(10, 11); // RX, TX

// ===== DHT11 =====
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ===== Motor Driver =====
int enA = 3;
int enB = 5;

int IN1 = 6;
int IN2 = 7;
int IN3 = 8;
int IN4 = 9;

// ===== Sensors =====
#define TURBIDITY_PIN A0
#define PH_PIN A2

void setup() {
  Serial.begin(9600);
  BT.begin(9600);
  dht.begin();

  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
 
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  analogWrite(enA, 200);
  analogWrite(enB, 200);
}

void loop() {

  // ===== BLUETOOTH CONTROL =====
  if (BT.available()) {
    char cmd = BT.read();

    if (cmd == 'F') forward();
    else if (cmd == 'B') backward();
    else if (cmd == 'L') left();
    else if (cmd == 'R') right();
    else if (cmd == 'S') stopMotors();
  }

  // ===== SENSOR READ =====

  // DHT11 Temperature
  float tempC = dht.readTemperature();

  // Turbidity
  int turb = analogRead(TURBIDITY_PIN);

  // pH
  int ph = analogRead(PH_PIN);
  float voltagePH = ph * 5.0 / 1023.0;
  float phVal = 7 + ((2.5 - voltagePH) * 3.5);
  if (phVal < 0) phVal = 0;
  if (phVal > 14) phVal = 14;

  // ===== PRINT =====
  Serial.print("Temp: "); Serial.print(tempC);
  Serial.print(" | pH: "); Serial.print(phVal);
  Serial.print(" | Turbidity: "); Serial.println(turb);

  BT.print("T:"); BT.print(tempC);
  BT.print(",pH:"); BT.print(phVal);
  BT.print(",Tb:"); BT.println(turb);

  delay(2000);
}

// ===== MOTOR FUNCTIONS =====
void forward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void left() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void right() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}