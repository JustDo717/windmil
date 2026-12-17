#include <Arduino.h>

float reading;
float motor = 0.0000;
float current = 0.0000;

const String DELIMETER = ",";

//발전기가 멈췄을 때 발생하는 오프셋
//int offset = 512;

void setup() {
  Serial.begin(9600);
  analogReference(INTERNAL);  // 아두이노 내부 레퍼런스 1.1V 사용하기
  //analogReference(DEFAULT);  // 아두이노 내부 레퍼런스 5V 사용하기
}

void loop() {
  for (int i=0;i<99;i++){
    reading = analogRead (0);
    if (reading > motor){motor = reading;}  // A0 입력으로 모터가 출력접전압 구하기 
    delay (1);
  }
  reading = analogRead (1);  //A1 입력으로 전류값 구하기
  current = (reading)/1024;
  current = current * 1100;   //저항 양단 전압 (내부 레퍼런스 1100mV)
  current = current / 110;     //저항값 110 ohm으로 전류 계산 (220옴 두개 병렬연결)
  //current = current * 5000;

  motor = motor/1024 * 1100;
  //motor = motor/1024 * 5000;

  Serial.print (motor, 4);  //소수점 4자리까지표현
  Serial.print (",");
  Serial.print (current, 4);
  Serial.print ('\n');
  motor = 0;
  delay (10);
}

void readVoltage(){
  motor = 0;
  for (int i=0;i<99;i++){
    reading = analogRead (0);
    if (reading > motor){motor = reading;}
    delay (1);
  }
}

void sendDataToSerial(){
  Serial.print (motor, 4);
  Serial.print (DELIMETER);
  Serial.print (current, 4);
  Serial.print ('\n');
}
