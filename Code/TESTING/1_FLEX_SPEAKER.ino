// serial monitor value at bottom for reference
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// DFPlayer communication
// Arduino D10 = RX, D11 = TX
SoftwareSerial mySerial(10, 11);
DFRobotDFPlayerMini player;

// Flex sensor
const int flexPin = A0;

// Adjust these after observing your sensor readings
const int BEND_THRESHOLD =275;
const int RELEASE_THRESHOLD = 250;

bool audioPlayed = false;

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);

  Serial.println("Flex Sensor + DFPlayer Test");

  delay(1500);

  if (!player.begin(mySerial)) {
    Serial.println("DFPlayer connection failed!");
    while (true) {
      delay(1000);
    }                                                                                  
  }

  player.volume(30);  // Volume: 0 to 30

  Serial.println("DFPlayer connected!");
  Serial.println("Bend the flex sensor to play audio.");
}

void loop() {
  int flexValue = analogRead(flexPin);

  Serial.print("Flex Value: ");
  Serial.println(flexValue);

  // Detect bending
  if (flexValue < BEND_THRESHOLD && !audioPlayed) {
    Serial.println("BENDING DETECTED!");
    player.playMp3Folder(3);

    audioPlayed = true;
  }

  // Reset when sensor returns to straight position
  if (flexValue > RELEASE_THRESHOLD) {
    audioPlayed = false;
  }

  delay(1000);
}


/*Flex Sensor + DFPlayer Test
DFPlayer connected!
Bend the flex sensor to play audio.
Flex Value: 0
BENDING DETECTED!
Flex Value: 0
Flex Value: 0
Flex Value: 0
Flex Value: 0
Flex Value: 0
Flex Value: 0
Flex Value: 20
Flex Value: 0
BENDING DETECTED!
Flex Value: 42
Flex Value: 0
BENDING DETECTED14
Flex Value: 0
Flex Value: 0
Flex Value: 0
Flex Value: 0
Flex Value: 0
*/


