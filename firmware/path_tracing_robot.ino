/*
 * Path-Tracing Robot — Arduino Nano + TB6612FNG + 5-ch TCRT5000 array
 * PID line follower. Black line on white floor (invert per your surface).
 *
 * Wiring (Nano):
 *   TB6612  PWMA -> D5   AIN1 -> D4   AIN2 -> D7
 *           PWMB -> D6   BIN1 -> D8   BIN2 -> D12
 *           STBY -> D13  VM -> 7.4 V pack, VCC -> 5 V buck, GND common
 *   IR array: analog out A1..A5 -> A0..A4 (left..right)
 *   Motors: M1 -> TB6612 OUTA, M2 -> OUTB (swap if reversed)
 */

// ---- pins ----
const int AIN1 = 4, AIN2 = 7, PWMA = 5;
const int BIN1 = 8, BIN2 = 12, PWMB = 6;
const int STBY = 13;
const int N = 5;                 // sensors
const int sensorPin[N] = { A0, A1, A2, A3, A4 };  // left -> right

// ---- PID gains (tune these) ----
float Kp = 0.06, Ki = 0.0004, Kd = 0.35;
float baseSpeed = 120;           // 0..255 cruise PWM
int   maxSpeed  = 200;
float integrator = 0;
float prevErr = 0;

// sensor weights, left..right
const float w[N] = { -2, -1, 0, 1, 2 };

// ---- calibration state ----
unsigned long calStart = 0;
bool calibrated = false;
int  blackMin[N], blackMax[N];   // per-sensor min/max seen

void setup() {
  pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT); pinMode(PWMA, OUTPUT);
  pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT); pinMode(PWMB, OUTPUT);
  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, HIGH);
  Serial.begin(9600);
  calStart = millis();
}

void loop() {
  int raw[N];
  readSensors(raw);

  if (!calibrated) {
    trackCalibration(raw);
    if (millis() - calStart > 4000) {   // 4 s of calibration
      calibrated = true;
      Serial.println(F("calibrated"));
    }
    stopMotors();
    return;
  }

  float err = lineError(raw);
  float pid = computePID(err);

  int left  = constrain(baseSpeed + pid, -maxSpeed, maxSpeed);
  int right = constrain(baseSpeed - pid, -maxSpeed, maxSpeed);
  setMotors(left, right);
}

// raw: high = white (reflected), low = black (absorbed) for TCRT5000 analog
void readSensors(int out[N]) {
  for (int i = 0; i < N; i++) out[i] = analogRead(sensorPin[i]);
}

void trackCalibration(int raw[N]) {
  for (int i = 0; i < N; i++) {
    blackMin[i] = raw[i];
    blackMax[i] = raw[i];
  }
  // keep rolling extremes so we know black and white levels
  static int lo[N], hi[N];
  for (int i = 0; i < N; i++) {
    lo[i] = min(lo[i], raw[i]);
    hi[i] = max(hi[i], raw[i]);
    blackMin[i] = lo[i];
    blackMax[i] = hi[i];
  }
}

// weighted centroid; 0 = dead centre. Works whether line is black-on-white
// (use normalized position) — invert if needed via SURFACE_INVERT.
float lineError(int raw[N]) {
  const bool invert = true;  // TCRT5000 analog: black -> LOW reading
  float num = 0, den = 0;
  for (int i = 0; i < N; i++) {
    float v = invert ? (float)raw[i] : (float)(1023 - raw[i]);
    // clamp: treat anything below mid as "line present"
    float presence = constrain(v, 0, 1023);
    num += w[i] * presence;
    den += presence;
  }
  if (den < 1) return prevErr;          // hold last error if line lost briefly
  prevErr = num / den;                   // range roughly -2..+2
  return prevErr;
}

float computePID(float err) {
  integrator = constrain(integrator + err, -300, 300);
  float d = err - prevErr;
  prevErr = err;
  return Kp * err + Ki * integrator + Kd * d * 10;
}

void setMotors(int l, int r) {
  drive(1, l);
  drive(2, r);
}

void drive(int m, int v) {
  if (m == 1) {
    digitalWrite(AIN1, v > 0); digitalWrite(AIN2, v < 0);
    analogWrite(PWMA, constrain(abs(v), 0, 255));
  } else {
    digitalWrite(BIN1, v > 0); digitalWrite(BIN2, v < 0);
    analogWrite(PWMB, constrain(abs(v), 0, 255));
  }
}

void stopMotors() {
  analogWrite(PWMA, 0); analogWrite(PWMB, 0);
  digitalWrite(AIN1, LOW); digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, LOW); digitalWrite(BIN2, LOW);
}