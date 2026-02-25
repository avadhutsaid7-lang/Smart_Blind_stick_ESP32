#include <HardwareSerial.h>
#include <TinyGPS++.h>

HardwareSerial gsm(1);
HardwareSerial gpsSerial(2);
TinyGPSPlus gps;

// -------- Ultrasonic --------
#define TRIG 5
#define ECHO 18
#define DIST_THRESHOLD 50

// -------- Soil --------
#define SOIL_PIN 34
#define MOIST_THRESHOLD 60
int dryValue = 3700;
int wetValue = 1500;

// -------- Voice --------
#define VOICE_OBS 25

// -------- Buzzer --------
#define BUZZER 27

// -------- Switch --------
#define SWITCH 15

// -------- GSM --------
#define GSM_RX 16
#define GSM_TX 17

// -------- GPS --------
#define GPS_RX 4

bool messageSent = false;
bool moistureTriggered = false;

// ---------------- ULTRASONIC ----------------
float getDistance() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);

  if (duration == 0) return -1;

  return (duration * 0.0343) / 2.0;
}

// ---------------- SOIL ----------------
int getMoisturePercent() {

  int value = analogRead(SOIL_PIN);
  value = constrain(value, wetValue, dryValue);

  return map(value, dryValue, wetValue, 0, 100);
}

// ---------------- GSM ----------------
bool sendCommand(String cmd, String expected, int timeout) {

  if (cmd != "") gsm.println(cmd);

  long start = millis();
  String response = "";

  while (millis() - start < timeout) {

    while (gsm.available()) {
      response += (char)gsm.read();
    }

    if (response.indexOf(expected) != -1) return true;
  }

  return false;
}

bool sendSMS(String number, String message) {

  if (!sendCommand("AT", "OK", 2000)) return false;
  if (!sendCommand("AT+CMGF=1", "OK", 2000)) return false;

  gsm.print("AT+CMGS=\"");
  gsm.print(number);
  gsm.println("\"");

  delay(1000);

  gsm.print(message);
  gsm.write(26);

  return sendCommand("", "OK", 10000);
}

// ---------------- GET GPS LOCATION ----------------
bool getGPSLocation(double &lat, double &lng) {

  Serial.println("Waiting for GPS fix...");

  unsigned long start = millis();

  while (millis() - start < 20000) {  // wait max 20 sec

    while (gpsSerial.available()) {
      gps.encode(gpsSerial.read());
    }

    if (gps.location.isValid()) {
      lat = gps.location.lat();
      lng = gps.location.lng();
      return true;
    }
  }

  return false;
}

// ---------------- SETUP ----------------
void setup() {

  Serial.begin(115200);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(VOICE_OBS, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(SWITCH, INPUT_PULLUP);

  digitalWrite(VOICE_OBS, LOW);
  digitalWrite(BUZZER, LOW);

  gsm.begin(9600, SERIAL_8N1, GSM_RX, GSM_TX);
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX, -1);

  Serial.println("System Ready...");
  delay(5000);
}

// ---------------- LOOP ----------------
void loop() {

  // ---------- EMERGENCY ----------
  if (digitalRead(SWITCH) == LOW && !messageSent) {

    Serial.println("Emergency Triggered");

    double lat, lng;

    if (getGPSLocation(lat, lng)) {

      String link = "https://maps.google.com/?q=" +
                    String(lat, 6) + "," + String(lng, 6);

      if (sendSMS("+911234567890", link)) {
        Serial.println("Location Sent");
        messageSent = true;
      } else {
        Serial.println("SMS Failed");
      }

    } else {
      Serial.println("No GPS Fix");
    }

    delay(2000);
  }

  if (digitalRead(SWITCH) == HIGH) {
    messageSent = false;
  }

  // ---------- OBSTACLE ----------
  float distance = getDistance();

  if (distance > 0 && distance <= DIST_THRESHOLD) {
    digitalWrite(VOICE_OBS, HIGH);
  } else {
    digitalWrite(VOICE_OBS, LOW);
  }

  // ---------- MOISTURE ----------
  int moisture = getMoisturePercent();

  if (moisture >= MOIST_THRESHOLD && !moistureTriggered) {

    moistureTriggered = true;

    digitalWrite(BUZZER, HIGH);
    delay(10000);          // 10 seconds
    digitalWrite(BUZZER, LOW);
  }

  if (moisture < MOIST_THRESHOLD) {
    moistureTriggered = false;
  }

  delay(100);
}