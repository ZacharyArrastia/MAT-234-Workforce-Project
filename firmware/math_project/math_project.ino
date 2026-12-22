// Loaded Die Auditor - MAT 234
#include <Wire.h>
#include <Servo.h>
#include <EEPROM.h>
#include <Adafruit_TCS34725.h>
Adafruit_TCS34725 tcs(TCS34725_INTEGRATIONTIME_101MS, TCS34725_GAIN_4X);
Servo cup;
const int BTN = 2, SERVO_PIN = 9;
int HOLD = 100, TIP = 0;              // cup angles: upright and pouring. Tune these.
float ref[6][3];                       // calibrated chroma (r, g, b) for faces 1-6
long rollNo = 0;
int dieId = 1;
 
void readChroma(float &r, float &g, float &b, long &c) {
  uint16_t R, G, B, C; float sr = 0, sg = 0, sb = 0; c = 0;
  for (int i = 0; i < 3; i++) {        // average 3 readings
    tcs.getRawData(&R, &G, &B, &C);
    sr += R; sg += G; sb += B; c += C;
  }
  float s = sr + sg + sb; if (s < 1) s = 1;
  r = sr / s; g = sg / s; b = sb / s; c /= 3;   // fractions: brightness cancels out
}
 
int classify(float r, float g, float b, float &dist) {
  int face = 0; float best = 1e9;
  for (int f = 0; f < 6; f++) {
    float d = sq(r - ref[f][0]) + sq(g - ref[f][1]) + sq(b - ref[f][2]);
    if (d < best) { best = d; face = f + 1; }
  }
  dist = sqrt(best) * 1000;            // small = confident match
  return face;
}
 
void calibrate(int face) {             // put that face up in the pocket first
  if (face < 1 || face > 6) return;
  float r, g, b; long c;
  readChroma(r, g, b, c);
  ref[face - 1][0] = r; ref[face - 1][1] = g; ref[face - 1][2] = b;
  EEPROM.put(0, ref);                  // survives unplugging
  Serial.print("# face "); Serial.print(face);
  Serial.print(" = "); Serial.print(r, 3); Serial.print(" ");
  Serial.print(g, 3); Serial.print(" "); Serial.println(b, 3);
}
 
void roll() {
  rollNo++;
  cup.write(TIP);  delay(700);         // pour
  cup.write(HOLD); delay(1500);        // wait for the die to settle
  float r, g, b, dist; long c;
  readChroma(r, g, b, c);
  int face = classify(r, g, b, dist);
  Serial.print(rollNo); Serial.print(",");
  Serial.print(dieId); Serial.print(",");
  Serial.print(face); Serial.print(",");
  Serial.print(dist, 1); Serial.print(",");
  Serial.print(r, 3); Serial.print(",");
  Serial.print(g, 3); Serial.print(",");
  Serial.print(b, 3); Serial.print(",");
  Serial.println(c);
}
 
void setup() {
  Serial.begin(115200);
  pinMode(BTN, INPUT_PULLUP);
  cup.attach(SERVO_PIN); cup.write(HOLD);
  if (!tcs.begin()) Serial.println("# SENSOR NOT FOUND: check SDA/SCL");
  EEPROM.get(0, ref);
  Serial.println("# c<n> calibrate face n | d<n> set die id | r or button = roll");
  Serial.println("roll,die,face,dist,r,g,b,clear");
}
 
void loop() {
  if (Serial.available()) {
    char ch = Serial.read();
    if (ch == 'c') calibrate(Serial.parseInt());
    if (ch == 'd') { dieId = Serial.parseInt(); Serial.print("# die "); Serial.println(dieId); }
    if (ch == 'r') roll();
  }
  if (digitalRead(BTN) == LOW) {
    delay(30); while (digitalRead(BTN) == LOW);
    roll();
  }
}
