#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// Define pins
#define DFPLAYER_RX 10  // Arduino pin 10 to DFPlayer TX
#define DFPLAYER_TX 11  // Arduino pin 11 to DFPlayer RX
#define SENSOR_PIN 12   // Arduino pin 12 to IR proximity sensor OUT

// Create SoftwareSerial object for DFPlayer
SoftwareSerial mySerial(DFPLAYER_RX, DFPLAYER_TX);

// Create DFPlayer object
DFRobotDFPlayerMini myDFPlayer;

// Variables
int currentTrack = 1;  // Start with track 001 (after renaming files to 001.mp3 etc.)
int lastSensorState = HIGH;  // Initialize to HIGH (no detection, assuming sensor starts HIGH)
const int numTracks = 14;  // Total tracks: 001 to 014
unsigned long lastTriggerTime = 0;  // For debouncing
const unsigned long debounceDelay = 1000;  // 1 second debounce to prevent rapid triggers
bool hasStarted = false;  // Flag to ensure playback only starts after first detection
const unsigned long playDelay = 2000;  // Customizable delay in milliseconds before playing audio after detection (e.g., 2000 = 2 seconds). Change this value as needed.

void setup() {
  // Initialize serial for debugging
  Serial.begin(9600);
  
  // Initialize SoftwareSerial for DFPlayer
  mySerial.begin(9600);
  
  // Initialize DFPlayer
  if (!myDFPlayer.begin(mySerial)) {
    Serial.println("DFPlayer not detected! Check wiring and SD card.");
    while (true);  // Halt if DFPlayer not found
  }
  
  // Set volume (0-30) - fixed from invalid value
  myDFPlayer.volume(30);
  
  // Set sensor pin as input
  pinMode(SENSOR_PIN, INPUT);
  
  // Check initial sensor state (should be HIGH for no detection)
  int initialSensorState = digitalRead(SENSOR_PIN);
  Serial.print("Initial sensor state: ");
  Serial.println(initialSensorState);
  if (initialSensorState == LOW) {
    Serial.println("WARNING: Sensor is LOW on startup (detecting something)! Check for obstructions or wiring. Playback will not start until it goes HIGH then LOW.");
  } else {
    Serial.println("Sensor is HIGH (no detection) - good.");
  }
  
  Serial.println("Setup complete. Files MUST be named 001.mp3 to 014.mp3 on the SD card. Waiting for first motion detection (LOW state) to start playback.");
  
  // Optional: Short delay to stabilize
  delay(2000);
}

void loop() {
  // Read sensor state
  int sensorState = digitalRead(SENSOR_PIN);
  
  // Check for falling edge (motion detected: from HIGH to LOW) with debounce
  if (sensorState == LOW && lastSensorState == HIGH && (millis() - lastTriggerTime > debounceDelay)) {
    // Update last trigger time
    lastTriggerTime = millis();
    
    // If this is the first detection, start playback
    if (!hasStarted) {
      hasStarted = true;
      Serial.println("First motion detected (sensor LOW). Starting playback sequence.");
    }
    
    // Customizable delay before playing audio
    Serial.print("Waiting ");
    Serial.print(playDelay / 1000.0);
    Serial.println(" seconds before playing...");
    delay(playDelay);
    
    // Interrupt current playback (if any)
    myDFPlayer.stop();
    delay(100);  // Small delay to ensure stop takes effect
    
    // Play the current track
    myDFPlayer.play(currentTrack);
    Serial.print("Playing track: ");
    Serial.println(currentTrack);
    
    // Move to next track
    currentTrack++;
    if (currentTrack > numTracks) {
      currentTrack = 1;  // Loop back to 001
      Serial.println("Looped back to track 1.");
    }
  }
  
  // Update last sensor state
  lastSensorState = sensorState;
  
  // Optional: Small delay to avoid excessive looping
  delay(100);
}