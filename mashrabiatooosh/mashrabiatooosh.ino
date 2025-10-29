// --- المكتبات ---
#include <IRremote.h>
#include <Servo.h>
#include <DHT.h>

// --- التعريفات ---
#define IR_RECEIVE_PIN 2      // البن الخاص بـ IR Receiver
#define DHTPIN 3              // البن الموصل بـ DHT11
#define DHTTYPE DHT11         // نوع الحساس
#define SERVO_RIGHT_PIN 5     // سيرفو اليمين
#define SERVO_LEFT_PIN 6      // سيرفو اليسار

// الأكواد القادمة من الريموت (من خلال السيريال مونيتور)
#define RIGHT_CODE 0xBF40FF00   // زر اليمين
#define LEFT_CODE  0xBB44FF00   // زر اليسار

// --- الكائنات ---
DHT dht(DHTPIN, DHTTYPE);
Servo servoRight;
Servo servoLeft;

int currentState = 0; // 0: وسط، 1: يمين، -1: يسار

void setup() {
  Serial.begin(9600);
  dht.begin();

  servoRight.attach(SERVO_RIGHT_PIN);
  servoLeft.attach(SERVO_LEFT_PIN);

  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);

  Serial.println("جاهز للعمل والتحكم بالمشربية!");
}

void loop() {
  float temp = dht.readTemperature();

  if (!isnan(temp)) {
    static bool lastAbove = false;
    static bool firstCheck = true;

    if (firstCheck || (temp > 30 && !lastAbove)) {
      moveRight();
      lastAbove = true;
      firstCheck = false;
    } else if (firstCheck || (temp <= 30 && lastAbove)) {
      moveLeft();
      lastAbove = false;
      firstCheck = false;
    }
  }

  if (IrReceiver.decode()) {
    unsigned long code = IrReceiver.decodedIRData.decodedRawData;
    Serial.print("تم استقبال كود الريموت: 0x");
    Serial.println(code, HEX);

    if (code == RIGHT_CODE) {
      moveRight();
    } else if (code == LEFT_CODE) {
      moveLeft();
    }

    IrReceiver.resume();
  }
}

void moveRight() {
  Serial.println("تحريك المشربية إلى اليمين");
  servoRight.write(0);
  servoLeft.write(0);
  currentState = 1;
}

void moveLeft() {
  Serial.println("تحريك المشربية إلى اليسار");
  servoRight.write(90);
  servoLeft.write(90);
  currentState = -1;
}
