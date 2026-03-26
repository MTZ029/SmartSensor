#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <SoftwareSerial.h>

// MPU6050 Accelerometer & Gyroscope
Adafruit_MPU6050 mpu;

// Vibration Sensor
const int vibrationPin = 15;
const int buzzerPin = 2;

// Bluetooth module
SoftwareSerial bluetoothSerial(10, 11); // RX, TX

// Thresholds
const float tempThreshold = 46.0;    // degrees C
const float gasThreshold = 600.0;    // ppm
const float motionThreshold = 20.0;  // m/s^2

// Variables
float temperature = 0.0;
float acceleration = 0.0;
int vibrationValue = 0;
unsigned long lastSendTime = 0;
const int sendInterval = 2000; // Send data every 2 seconds

void setup() {
  // Initialize serial communications
  Serial.begin(115200);
  bluetoothSerial.begin(9600);
  
  // Initialize MPU6050
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }
  Serial.println("MPU6050 Found!");
  
  // Set up MPU6050
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_5_HZ);
  
  // Set up pins
  pinMode(buzzerPin, OUTPUT);
  pinMode(vibrationPin, INPUT);
  
  delay(100);
}

void loop() {
  // Get MPU6050 data
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  
  // Read temperature from MPU6050
  temperature = temp.temperature;
  
  // Calculate total acceleration
  acceleration = sqrt(pow(a.acceleration.x, 2) + pow(a.acceleration.y, 2) + pow(a.acceleration.z, 2));
  
  // Read vibration sensor
  vibrationValue = analogRead(vibrationPin);
  
  // Check if it's time to send data
  if (millis() - lastSendTime >= sendInterval) {
    // Send data via Bluetooth
    sendData();
    lastSendTime = millis();
  }
  
  // Check for alerts
  checkAlerts();
  
  // Check for SOS messages from app
  if (bluetoothSerial.available()) {
    String command = bluetoothSerial.readString();
    command.trim();
    
    if (command == "SOS") {
      // Trigger SOS response (e.g., activate buzzer)
      triggerSOS();
    }
  }
  
  delay(100); // Short delay for stability
}

void sendData() {
  // Format data as JSON for the app
  String jsonData = "{";
  jsonData += "\"temperature\":" + String(temperature);
  jsonData += ",\"gas\":" + String(vibrationValue); // Using vibration sensor as gas sensor for demo
  jsonData += ",\"motion\":" + String(acceleration > motionThreshold);
  jsonData += "}";
  
  // Send to Serial (for debugging)
  Serial.println(jsonData);
  
  // Send to Bluetooth
  bluetoothSerial.println(jsonData);
  
  // Also send in a simple format for apps that can't parse JSON
  bluetoothSerial.print("T:");
  bluetoothSerial.print(temperature);
  bluetoothSerial.print(",G:");
  bluetoothSerial.print(vibrationValue);
  bluetoothSerial.print(",M:");
  bluetoothSerial.println(acceleration > motionThreshold ? "1" : "0");
}

void checkAlerts() {
  // Check temperature
  if (temperature > tempThreshold) {
    Serial.println("ALERT: High Temperature");
    activateBuzzer(500);
  }
  
  // Check vibration (gas)
  if (vibrationValue > gasThreshold) {
    Serial.println("ALERT: High Gas Level");
    activateBuzzer(1000);
  }
  
  // Check motion
  if (acceleration > motionThreshold) {
    Serial.println("ALERT: Motion Detected");
    activateBuzzer(250);
  }
}

void activateBuzzer(int duration) {
  digitalWrite(buzzerPin, HIGH);
  delay(duration);
  digitalWrite(buzzerPin, LOW);
}

void triggerSOS() {
  // SOS pattern: 3 short, 3 long, 3 short beeps
  // Short beeps
  for (int i = 0; i < 3; i++) {
    digitalWrite(buzzerPin, HIGH);
    delay(200);
    digitalWrite(buzzerPin, LOW);
    delay(200);
  }
  
  delay(300);
  
  // Long beeps
  for (int i = 0; i < 3; i++) {
    digitalWrite(buzzerPin, HIGH);
    delay(600);
    digitalWrite(buzzerPin, LOW);
    delay(200);
  }
  
  delay(300);
  
  // Short beeps
  for (int i = 0; i < 3; i++) {
    digitalWrite(buzzerPin, HIGH);
    delay(200);
    digitalWrite(buzzerPin, LOW);
    delay(200);
  }
} 