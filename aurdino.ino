// Capacitor Charge & Discharge Monitor
// Pin D7 = charge/discharge control
// Pin A0 = voltage measurement

const int CHARGE_PIN = 8;
const int SENSE_PIN  = A0;

// Time constants (ms)
const unsigned long CHARGE_TIME    = 5000;  // charge for 5 seconds
const unsigned long DISCHARGE_TIME = 5000;  // discharge for 5 seconds
const unsigned long SAMPLE_INTERVAL = 50;   // measure every 50ms

// Arduino supply voltage (5V for Uno, 3.3V for some boards)
const float VCC = 5.0;

void setup() {
  Serial.begin(9600);
  pinMode(CHARGE_PIN, OUTPUT);
  digitalWrite(CHARGE_PIN, LOW);  // start discharged
  
  Serial.println("Time(ms), Voltage(V), State");
}

void loop() {
  // ---- CHARGING PHASE ----
  Serial.println("# STATE: CHARGING");
  digitalWrite(CHARGE_PIN, HIGH);  // apply 5V through resistor
  
  unsigned long startTime = millis();
  while (millis() - startTime < CHARGE_TIME) {
    unsigned long elapsed = millis() - startTime;
    float voltage = readVoltage();
    
    Serial.print(elapsed);
    Serial.print(", ");
    Serial.print(voltage, 3);
    Serial.println(", CHARGE");
    
    delay(SAMPLE_INTERVAL);
  }

  // ---- DISCHARGING PHASE ----
  Serial.println("# STATE: DISCHARGING");
  digitalWrite(CHARGE_PIN, LOW);   // connect to GND through resistor
  
  startTime = millis();
  while (millis() - startTime < DISCHARGE_TIME) {
    unsigned long elapsed = millis() - startTime;
    float voltage = readVoltage();
    
    Serial.print(elapsed);
    Serial.print(", ");
    Serial.print(voltage, 3);
    Serial.println(", DISCHARGE");
    
    delay(SAMPLE_INTERVAL);
  }

  // Brief pause before next cycle
  delay(500);
}

float readVoltage() {
  int raw = analogRead(SENSE_PIN);      // 0–1023
  return (raw / 1023.0) * VCC;          // convert to volts
}