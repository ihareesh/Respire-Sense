// Pin definitions
const int trigPin = 9; // Trigger pin for ultrasonic sensor
const int echoPin = 10; // Echo pin for ultrasonic sensor
const int alertPin = 8; // Buzzer/LED for abnormal breathing alert

// Variables for breathing measurement
float distance = 0; // Current distance measured by the ultrasonic sensor
float maxDistance = 0; // Maximum distance during a breathing cycle (exhalation)
float minDistance = 500; // Minimum distance during a breathing cycle (inhalation)
bool isExhale = false; // State to track exhalation
unsigned long lastBreathTime = 0; // Time of the last detected breath
unsigned long currentTime = 0; // Current time
unsigned int breathRate = 0; // Breaths per minute (BPM)
int breaths = 0; // Number of breaths in a minute

// Timing variables
const unsigned long interval = 60000; // 60 seconds for BPM calculation
unsigned long startTime = 0; // Start time for counting breaths

void setup() {
  // Initialize pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(alertPin, OUTPUT);
  
  // Initialize serial communication
  Serial.begin(9600);
  
  // Start timer
  startTime = millis();
  Serial.println("Setup complete. Starting measurement...");
}

void loop() {
  // Measure distance using the ultrasonic sensor
  distance = measureDistance();
  
  // Debug: Print the measured distance
  Serial.print("Measured Distance: ");
  Serial.println(distance);
  
  // Track maximum and minimum distances
  if (distance < minDistance) {
    minDistance = distance; // Update minimum distance (inhale)
  }
  if (distance > maxDistance) {
    maxDistance = distance; // Update maximum distance (exhale)
  }
  
  // Detect a full respiratory cycle
  if (!isExhale && (maxDistance - distance) > 1.5) {
    Serial.println("Exhale detected"); // Debug
    isExhale = true;
  }
  
  if (isExhale && (distance - minDistance) > 1.5) {
    Serial.println("Inhale detected"); // Debug
    isExhale = false;
    breaths++;
    lastBreathTime = millis(); // Record time of breath
    Serial.print("Breaths detected: ");
    Serial.println(breaths);
    
    // Reset max and min distances for the next cycle
    maxDistance = 0;
    minDistance = 500;
  }
  
  // Calculate breath rate (BPM) after 1 minute
  currentTime = millis();
  if (currentTime - startTime >= interval) {
    breathRate = breaths; // Set BPM
    breaths = 0; // Reset breath counter
    
    // Print BPM to serial monitor
    Serial.print("Breathing Rate (BPM): ");
    Serial.println(breathRate);
    
    // Trigger alert if BPM is abnormal
    if (breathRate < 12 || breathRate > 20) { // Normal range: 12-20 BPM
      Serial.println("Abnormal BPM detected. Triggering alert...");
      triggerAlert();
    } else {
      noTone(alertPin);
    }
    
    // Stop the program after 1 minute
    Serial.println("Program completed. Stopping further execution.");
    while (true) {
      // Infinite loop to halt further execution
      delay(1000); // Small delay to avoid overloading
    }
  }
  
  // Alert if no breath detected for 10 seconds
  if (millis() - lastBreathTime > 10000) {
    Serial.println("No breath detected for 10 seconds!");
    triggerAlert();
  }
  
  delay(500); // Small delay to stabilize readings
}

// Function to measure distance using the ultrasonic sensor
float measureDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Measure the duration of the echo signal
  long duration = pulseIn(echoPin, HIGH);
  
  // Calculate distance in cm
  float distance = (duration * 0.034) / 2;
  return distance;
}

// Function to trigger an alert
void triggerAlert() {
  tone(alertPin, 1000, 100); // Produce a 1 kHz sound for 100 ms
  delay(100); // Short delay to ensure alert is noticeable
}
