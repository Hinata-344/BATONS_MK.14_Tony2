#include <Servo.h>  // Servoライブラリの読み込み

#define trigPin A0   // トリガーピンをD8に
#define echoPin 12   // エコーピンをD9に
float Duration = 0;  // 計測した時間
float Distance = 0;  // 距離
Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;
const int RES_PIN = A1;
const int TOUCH_PIN = A2;
const int HOME_POS4 = 86;
const int HOME_POS3 = 87;
const int HOME_POS2 = 98;
const int HOME_POS1 = 94;
int backCount;
enum Direction { GO,
                 BACK,
                 RIGHT,
                 LEFT,
                 STOP,
                 NADE };
Direction logs[] = { STOP, STOP, STOP };
Direction temps[] = { STOP, STOP, STOP };
const int MAX_LOGS = 3;

void moveS(int number, int angle) {
  switch (number) {
    case 1:
      servo1.write(HOME_POS1 + angle - 90);
      break;
    case 2:
      servo2.write(HOME_POS2 + angle - 90);
      break;
    case 3:
      servo3.write(HOME_POS3 + angle - 90);
      break;
    case 4:
      servo4.write(HOME_POS4 + angle - 90);
      break;
  }
}
void inLog(Direction plus) {
  for (int i = 0; i < MAX_LOGS; i++) {
    logs[i + 1] = temps[i];
  }
  logs[0] = plus;
  for (int i = 0; i < MAX_LOGS; i++) {
    Serial.print(logs[i]);
    temps[i] = logs[i];
  }
  Serial.println(" ");
}
void move(Direction direction) {
  switch (direction) {
    case GO:
      inLog(GO);
      //右 GO
      moveS(1, 135);
      delay(150);
      moveS(3, 45);
      delay(100);
      moveS(1, 90);
      delay(100);
      moveS(3, 90);
      delay(100);
      //左 GO
      moveS(2, 45);
      delay(150);
      moveS(4, 135);
      delay(100);
      moveS(2, 90);
      delay(100);
      moveS(4, 90);
      delay(100);
      break;
    case BACK:
      inLog(BACK);
      //右 BACK
      moveS(3, 45);
      delay(150);
      moveS(1, 135);
      delay(100);
      moveS(3, 90);
      delay(100);
      moveS(1, 90);
      delay(100);
      //左 BACK
      moveS(4, 135);
      delay(150);
      moveS(2, 45);
      delay(100);
      moveS(4, 90);
      delay(100);
      moveS(2, 90);
      delay(100);
      break;
    case RIGHT:
      inLog(RIGHT);
      //右 BACK
      moveS(3, 45);
      delay(150);
      moveS(1, 135);
      delay(100);
      moveS(3, 90);
      delay(100);
      moveS(1, 90);
      delay(100);
      //左 GO
      moveS(2, 45);
      delay(150);
      moveS(4, 135);
      delay(100);
      moveS(2, 90);
      delay(100);
      moveS(4, 90);
      delay(100);
      break;
    case LEFT:
      inLog(LEFT);
      //右 GO
      moveS(1, 135);
      delay(150);
      moveS(3, 45);
      delay(100);
      moveS(1, 90);
      delay(100);
      moveS(3, 90);
      delay(100);
      //左 BACK
      moveS(4, 135);
      delay(150);
      moveS(2, 45);
      delay(100);
      moveS(4, 90);
      delay(100);
      moveS(2, 90);
      delay(100);
      break;
    case STOP:
      inLog(STOP);
      moveS(1, 90);
      moveS(2, 90);
      moveS(3, 90);
      moveS(4, 90);
      return;
    case NADE:
      inLog(NADE);
      moveS(1, 90);
      moveS(2, 90);
      moveS(3, 40);
      moveS(4, 140);
      delay(250);
      while (touch() == 1) {
        for (int angle = 90; angle <= 140; angle++) {
          moveS(4, angle);
          moveS(3, 180 - angle);
          delay(10);
        }
        for (int angle = 90; angle <= 140; angle++) {
          moveS(1, angle);
          moveS(2, 180 - angle);
          moveS(3, angle - 50);
          moveS(4, 230 - angle);
          delay(10);
        }
        for (int angle = 140; angle >= 90; angle--) {
          moveS(1, angle);
          moveS(2, 180 - angle);
          delay(10);
        }
        for (int angle = 90; angle <= 140; angle++) {
          moveS(4, angle);
          moveS(3, 180 - angle);
          delay(10);
        }
        delay(250);
        moveS(1, 90);
        moveS(2, 90);
        moveS(3, 90);
        moveS(4, 90);
        delay(250);
      }
      break;
  }
}
void meas() {
  digitalWrite(trigPin, LOW);  // 計測前に一旦トリガーピンをLowに
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);  // トリガーピンを10μsの時間だけHighに
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  Duration = pulseIn(echoPin, HIGH);          // エコーピンからの入力
  Duration = Duration / 2;                    // 距離を1/2に
  Distance = Duration * 340 * 100 / 1000000;  // 音速を掛けて単位をcmに
  Serial.println(Distance);
  delay(10);
}
bool touch() {  //0:LOW:タッチされていない　 1:HIGH:タッチされている
  int count = 0;
  digitalWrite(RES_PIN, HIGH);
  while (!digitalRead(TOUCH_PIN) == HIGH) {
    count++;
    delayMicroseconds(1);
  }
  delayMicroseconds(500);
  //Serial.println(count);
  digitalWrite(RES_PIN, LOW);
  delayMicroseconds(500);
  if (count > 0) {
    Serial.println("Touch_ON");
    return 1;
  } else {
    Serial.println("Touch_OFF");
    return 0;
  }
}
void control() {
  Direction sample[] = { BACK, GO, BACK };
  int OK = 0;
  for (int i; i < 3; i++) {
    if (sample[i] == logs[i]) {
      OK += 1;
    }
    delay(10);
  }
  meas();
  Serial.println(OK);
  if (touch() == 1) {
    move(NADE);
  } /* else if (OK == MAX_LOGS) {
    for (int i; i < 3; i++) {
      Serial.println("OK : 3 == RIGHT");
      move(RIGHT);
      delay(100);
    }
  }*/
  else if (Distance <= 10) {
    Serial.println("BACK");
    move(BACK);
    delay(10);
    for (int i; i < 3; i++) {
      Serial.println("OK : 3 == RIGHT");
      move(RIGHT);
      delay(100);
    }
  } else if (Distance > 10) {
    Serial.println("GO");
    move(GO);
  }
}

void setup() {
  pinMode(RES_PIN, OUTPUT);
  pinMode(TOUCH_PIN, INPUT);
  pinMode(echoPin, INPUT);   // エコーピンを入力に
  pinMode(trigPin, OUTPUT);  // トリガーピンを出力に
  pinMode(13, OUTPUT);
  servo4.attach(4, 500, 2400);   //4
  servo3.attach(5, 500, 2400);   //5
  servo2.attach(8, 500, 2400);   //8
  servo1.attach(10, 500, 2400);  //9
  Serial.begin(9600);
  moveS(4, 90);
  moveS(2, 90);
  moveS(3, 90);
  moveS(4, 90);
  delay(1000);
}
void loop() {
  control();
  delay(10);
}
