// SERIAL MONITIOR VALUES ARE GIVEN AS REFERENCE AT THE BOTTOM OF CODE


#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

SoftwareSerial mySerial(10, 11); // Uno RX = 10, TX = 11
DFRobotDFPlayerMini player;

const int NUM_SENSORS = 4;
const int flexPins[NUM_SENSORS] = {A0, A1, A2, A3};

// Calibrated thresholds from your Serial Monitor log (values RISE when bent)
const int BEND_THRESHOLD[NUM_SENSORS]    = {290, 250, 250, 270};
const int RELEASE_THRESHOLD[NUM_SENSORS] = {275, 215, 215, 255};

bool fingerBent[NUM_SENSORS] = {false, false, false, false};
bool gestureLocked = false;
bool settling = false;
unsigned long firstBendTime = 0;

const unsigned long SETTLE_DELAY_MS = 250; // Waits 250 ms so all fingers finish bending together

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);

  delay(1500);

  if (!player.begin(mySerial)) {
    Serial.println("DFPlayer connection failed! Check D10/D11, 5V/GND, and SD card.");
    while (true);
  }

  player.volume(30);
  Serial.println("Ready: 4 Flex Sensors - 8 Gesture Combinations (Volume 28)");
}

void loop() {
  bool anyBent = false;
  bool allReleased = true;

  // 1. Read all 4 sensors and update each finger's state
  for (int i = 0; i < NUM_SENSORS; i++) {
    int val = analogRead(flexPins[i]);

    Serial.print("S");
    Serial.print(i + 1);
    Serial.print(":");
    Serial.print(val);
    Serial.print("\t");

    // Ignore 0 or 1023 wiring glitches
    if (val == 0 || val >= 900) {
      continue;
    }

    if (val > BEND_THRESHOLD[i]) {
      fingerBent[i] = true;
    } else if (val < RELEASE_THRESHOLD[i]) {
      fingerBent[i] = false;
    }

    if (fingerBent[i]) {
      anyBent = true;
      allReleased = false;
    }
  }
  Serial.println();

  // 2. Unlock once ALL 4 fingers return straight
  if (allReleased && gestureLocked) {
    gestureLocked = false;
    settling = false;
    Serial.println("[HAND RELEASED] Ready for next gesture");
  }

  // 3. Start 250 ms settle timer when the first finger bends
  if (anyBent && !gestureLocked && !settling) {
    settling = true;
    firstBendTime = millis();
  }

  // 4. After 250 ms, check the combined finger pattern and play audio
  if (settling && !gestureLocked && (millis() - firstBendTime >= SETTLE_DELAY_MS)) {
    settling = false;

    // Encode S1..S4 into a 4-bit pattern (S1=1, S2=2, S3=4, S4=8)
    int pattern = (fingerBent[0] ? 1 : 0) |
                  (fingerBent[1] ? 2 : 0) |
                  (fingerBent[2] ? 4 : 0) |
                  (fingerBent[3] ? 8 : 0);

    int track = 0;
    const char* label = "";

    switch (pattern) {
      case 0b1111: // S1 + S2 + S3 + S4
        track = 1; label = "Hi"; break;
      case 0b0001: // Only S1
        track = 2; label = "Thank you"; break;
      case 0b0010: // Only S2
        track = 3; label = "Good morning"; break;
      case 0b0100: // Only S3
        track = 4; label = "Yes"; break;
      case 0b1000: // Only S4
        track = 5; label = "No"; break;
      case 0b0011: // S1 + S2
        track = 6; label = "Please help me"; break;
      case 0b1100: // S3 + S4
        track = 7; label = "Good evening"; break;
      case 0b0111: // S1 + S2 + S3
        track = 8; label = "Good night"; break;
      default:
        // Unmapped finger combination: wait until fingers settle or release
        break;
    }

    if (track > 0) {
      Serial.print("[GESTURE] ");
      Serial.print(label);
      Serial.print(" -> Playing 000");
      Serial.print(track);
      Serial.println(".mp3");

      player.playMp3Folder(track);
      gestureLocked = true; // Lock until all 4 fingers open back up
    }
  }

  delay(1000);
}


/*  SERIAL MONITOR REFERENCES 
Ready: 4 Flex Sensors - 8 Gesture Combinations (Volume 28)
S1:277	S2:213	S3:224	S4:251	
S1:278	S2:212	S3:224	S4:250	
S1:342	S2:212	S3:224	S4:251	
S1:328	S2:212	S3:224	S4:251	
[GESTURE] Thank you -> Playing 0002.mp3
S1:274	S2:213	S3:224	S4:251	
[HAND RELEASED] Ready for next gesture
S1:274	S2:224	S3:224	S4:251	
S1:275	S2:234	S3:224	S4:252	
S1:275	S2:250	S3:224	S4:251	
S1:275	S2:214	S3:224	S4:252	
S1:276	S2:207	S3:225	S4:252	
S1:277	S2:208	S3:224	S4:252	
S1:276	S2:257	S3:224	S4:253	
S1:276	S2:242	S3:224	S4:252	
[GESTURE] Good morning -> Playing 0003.mp3
S1:277	S2:208	S3:224	S4:252	
[HAND RELEASED] Ready for next gesture
S1:277	S2:209	S3:249	S4:252	
S1:277	S2:214	S3:215	S4:253	
[GESTURE] Yes -> Playing 0004.mp3
S1:277	S2:214	S3:216	S4:249	
S1:277	S2:215	S3:216	S4:263	
S1:277	S2:215	S3:216	S4:282	
*/
