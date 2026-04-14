#define TRIG_PIN D5
#define ECHO_PIN D6

#define LED_HIJAU D1
#define LED_MERAH D2

const int batas_jarak = 10; // cm

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LED_HIJAU, OUTPUT);
  pinMode(LED_MERAH, OUTPUT);

  digitalWrite(LED_HIJAU, LOW);
  digitalWrite(LED_MERAH, LOW);

  Serial.println("Smart Parking System Ready 🚗");
}

void loop() {
  long jarak = bacaJarak();

  Serial.print("Jarak: ");
  Serial.println(jarak);

  if (jarak > 0 && jarak <= batas_jarak) {
    // TERISI
    digitalWrite(LED_HIJAU, HIGH);
    digitalWrite(LED_MERAH, LOW);
    Serial.println("Status: TERISI 🟢");
  } 
  else {
    // KOSONG
    digitalWrite(LED_HIJAU, LOW);
    digitalWrite(LED_MERAH, HIGH);
    Serial.println("Status: KOSONG 🔴");
  }

  delay(500);
}

long bacaJarak() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) return 0;

  long jarak = duration * 0.034 / 2;
  return jarak;
}