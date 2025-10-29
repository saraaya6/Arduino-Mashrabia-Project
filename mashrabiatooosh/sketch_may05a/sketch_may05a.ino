// تعريف البنات
int in1 = 9;
int in2 = 10;

void setup() {
  // تعريف البنات كمخرجات
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
}

void loop() {
  // حركة للأمام
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  delay(2000);  // انتظر ثانيتين

  // إيقاف
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  delay(1000);  // انتظر ثانية

  // حركة للخلف
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  delay(2000);  // انتظر ثانيتين

  // إيقاف
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  delay(1000);  // انتظر ثانية
}
