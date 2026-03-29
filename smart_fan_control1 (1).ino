// C++ code
//

#include <DHT.h>

// --- Pin Definitions ---
#define DHTPIN 11
#define DHTTYPE DHT11
#define FAN_PIN 3      // PWM speed control → L293D EN1
#define FAN_IN1 6      // Direction control → L293D IN1
#define LED_BLUE 9     // Stage 1 — Cold
#define LED_BLUE_3 10    // Stage 2 — WARM
#define LED_BLUE_2 8   // Stage 3 — COOL

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(FAN_PIN, OUTPUT);
  pinMode(FAN_IN1, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
  pinMode(LED_BLUE_3, OUTPUT);
  pinMode(LED_BLUE_2, OUTPUT);

  digitalWrite(FAN_IN1, HIGH); // Set motor direction
}

void loop() {
  delay(2000); // DHT11 needs 2 seconds between readings

  float temperature = dht.readTemperature();

  // Check if reading is valid
  if (isnan(temperature)) {
    Serial.println("Sensor error! Check DHT11 wiring.");
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  // --- Turn off all LEDs first ---
  digitalWrite(LED_BLUE, LOW);
  digitalWrite(LED_BLUE_3, LOW);
  digitalWrite(LED_BLUE_2, LOW);

  // --- Stage Logic ---
  if (temperature > 16 && temperature < 28) {
    // STAGE 2 — Cool, Fan Low Speed, Green LED
    analogWrite(FAN_PIN, 80);
    digitalWrite(LED_BLUE, HIGH);
    Serial.println("Stage 2: Fan LOW (Cool)");

  } else if (temperature >= 28 && temperature < 33) {
    // STAGE 2 — Warm, Fan Medium Speed, Yellow LED
    analogWrite(FAN_PIN, 200);
    digitalWrite(LED_BLUE_3, HIGH);
    Serial.println("Stage 3: Fan MEDIUM (Warm)");

  } else {
    // STAGE 3 — Hot, Fan Full Speed, Red LED
    analogWrite(FAN_PIN, 255);
    digitalWrite(LED_BLUE_2, HIGH);
    Serial.println("Stage 4: Fan FULL SPEED (Hot!)");
  }
}