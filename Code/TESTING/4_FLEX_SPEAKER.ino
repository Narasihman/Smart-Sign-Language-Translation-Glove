#include <SoftwareSerial.h>   
#include <DFRobotDFPlayerMini.h>                                     

SoftwareSerial mySerial(10, 11); // Uno RX = 10, TX = 11
DFRobotDFPlayerMini player;

const int NUM_SENSORS = 4;
const int flexPins[NUM_SENSORS]   = {A0, A1, A2, A3};
const int audioFiles[NUM_SENSORS] = {2, 3, 4, 5}; // S1->0002, S2->0003, S3->0004, S4->0005

// Calibrated from your latest Serial Monitor output (low sensitivity)
const int BEND_THRESHOLD[NUM_SENSORS]    = {320, 250, 260, 290};                                 // FIRST TEST EACH SENSOR SEPARATELY  THEN NOTE ITS BASE VALUE 
const int RELEASE_THRESHOLD[NUM_SENSORS] = {300, 230, 225, 270};                                  // IF 230 MEANS RELEASE SET AT 235 AND BEND 260 

bool audioPlayed[NUM_SENSORS] = {false, false, false, false};

unsigned long lastPlayTime = 0;
const unsigned long PLAY_GAP_MS = 1000; // 1-second gap between audio triggers

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);

  delay(1500);

  if (!player.begin(mySerial)) {
    Serial.println("DFPlayer connection failed! Check D10/D11, 5V/GND, and SD card.");
    while (true);
  }

  player.volume(29);
  Serial.println("Ready: 4 Flex Sensors Active (Audio 0002 - 0005)");
}

void loop() {
  for (int i = 0; i < NUM_SENSORS; i++) {
    int val = analogRead(flexPins[i]);

    Serial.print("S");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(val);
    Serial.print("\t");

    // Ignore 0 or 1023 wiring glitches
    if (val == 0 || val >= 900) {
      continue;
    }

    // Trigger immediately on a deep bend if 1 second has passed since last audio
    if (val > BEND_THRESHOLD[i] && !audioPlayed[i]) {
      if (millis() - lastPlayTime >= PLAY_GAP_MS) {
        Serial.print("\n[SENSOR ");
        Serial.print(i + 1);
        Serial.print("] Bent (");
        Serial.print(val);
        Serial.print(") -> Playing 000");
        Serial.print(audioFiles[i]);
        Serial.println(".mp3");

        player.playMp3Folder(audioFiles[i]);
        lastPlayTime = millis();
        audioPlayed[i] = true;
      }
    }

    // Unlock sensor once finger straightens back below RELEASE_THRESHOLD
    if (val < RELEASE_THRESHOLD[i] && audioPlayed[i]) {
      Serial.print("\n[SENSOR ");
      Serial.print(i + 1);
      Serial.println("] Released");
      audioPlayed[i] = false;
    }
  }

  Serial.println();
  delay(1000);
}



/* SERIAL MONITOR  CORRECT OUTPUT

Ready: 4 Flex Sensors Active (Audio 0002 - 0005)
S1: 293	S2: 229	S3: 220	S4: 258	
S1: 293	S2: 229	S3: 220	S4: 258	
S1: 292	S2: 229	S3: 220	S4: 258	
S1: 292	S2: 229	S3: 220	S4: 258	
S1: 344	
[SENSOR 1] Bent (344) -> Playing 0002.mp3
S2: 229	S3: 220	S4: 257	
S1: 290	
[SENSOR 1] Released
S2: 230	S3: 220	S4: 258	
S1: 376	
[SENSOR 1] Bent (376) -> Playing 0002.mp3
S2: 229	S3: 220	S4: 258	
S1: 290	
[SENSOR 1] Released
S2: 230	S3: 220	S4: 258	
S1: 290	S2: 229	S3: 220	S4: 258	
S1: 291	S2: 275	
[SENSOR 2] Bent (275) -> Playing 0003.mp3
S3: 220	S4: 258	
S1: 291	S2: 224	
[SENSOR 2] Released
S3: 219	S4: 258	
S1: 291	S2: 226	S3: 230	S4: 258	
S1: 291	S2: 226	S3: 260	S4: 258	
S1: 292	S2: 227	S3: 214	S4: 258	
S1: 292	S2: 227	S3: 235	S4: 258	
S1: 292	S2: 227	S3: 267	
[SENSOR 3] Bent (267) -> Playing 0004.mp3
S4: 258	
S1: 292	S2: 227	S3: 214	
[SENSOR 3] Released
S4: 258	
S1: 292	S2: 228	S3: 215	S4: 258	
S1: 292	S2: 228	S3: 225	S4: 258	
S1: 292	S2: 228	S3: 225	S4: 258	
S1: 292	S2: 228	S3: 229	S4: 258	
S1: 292	S2: 228	S3: 223	S4: 258	
S1: 292	S2: 228	S3: 222	S4: 258	
S1: 292	S2: 228	S3: 238	S4: 258	
S1: 292	S2: 228	S3: 210	S4: 258	
S1: 292	S2: 229	S3: 212	S4: 292	
[SENSOR 4] Bent (292) -> Playing 0005.mp3

S1: 292	S2: 228	S3: 213	S4: 339	
S1: 292	S2: 229	S3: 213	S4: 420	
S1: 292	S2: 229	S3: 214	S4: 268	
[SENSOR 4] Released

S1: 292	S2: 229	S3: 215	S4: 309	
[SENSOR 4] Bent (309) -> Playing 0005.mp3

S1: 292	S2: 229	S3: 215	S4: 255	
[SENSOR 4] Released

S1: 292	S2: 229	S3: 417	
[SENSOR 3] Bent (417) -> Playing 0004.mp3
S4: 256	
S1: 292	S2: 229	S3: 336	S4: 256	
S1: 292	S2: 228	S3: 244	S4: 257	
S1: 293	S2: 229	S3: 267	S4: 257	
S1: 292	S2: 228	S3: 258	S4: 257	
S1: 293	S2: 229	S3: 357	S4: 257	
S1: 292	S2: 229	S3: 251	S4: 257	
S1: 292	S2: 229	S3: 257	S4: 257	
S1: 292	S2: 229	S3: 241	S4: 257	
S1: 292	S2: 229	S3: 273	S4: 258	
S1: 293	S2: 229	S3: 318	S4: 258	
S1: 292	S2: 229	S3: 298	S4: 258	
S1: 293	S2: 229	S3: 291	S4: 258	
S1: 292	S2: 229	S3: 263	S4: 258	
S1: 292	S2: 229	S3: 330	S4: 258	
S1: 292	S2: 229	S3: 288	S4: 258	
S1: 292	S2: 229	S3: 324	S4: 258	
S1: 292	S2: 229	S3: 253	S4: 258	
S1: 292	S2: 229	S3: 263	S4: 258	
S1: 292	S2: 229	S3: 310	S4: 258	
S1: 293	S2: 229	S3: 269	S4: 258	
S1: 292	S2: 229	S3: 268	S4: 258	
S1: 292	S2: 229	S3: 271	S4: 258	
S1: 292	S2: 229	S3: 214	
[SENSOR 3] Released
S4: 258	
S1: 292	S2: 229	S3: 214	S4: 258	
S1: 293	S2: 229	S3: 215	S4: 258	
S1: 292	S2: 229	S3: 215	S4: 258	
S1: 292	S2: 229	S3: 216	S4: 258	
S1: 293	S2: 229	S3: 216	S4: 258	
S1: 292	S2: 229	S3: 217	S4: 258	
S1: 293	S2: 229	S3: 217	S4: 258	
S1: 293	S2: 229	S3: 217	S4: 258	
S1: 293	S2: 229	S3: 218	S4: 258	
S1: 293	S2: 229	S3: 218	S4: 258	
S1: 343	
[SENSOR 1] Bent (343) -> Playing 0002.mp3
S2: 229	S3: 218	S4: 258	
S1: 385	S2: 229	S3: 218	S4: 258	
S1: 299	
[SENSOR 1] Released
S2: 230	S3: 218	S4: 258	
S1: 293	S2: 229	S3: 218	S4: 258	
S1: 289	S2: 229	S3: 218	S4: 258	
S1: 290	S2: 229	S3: 218	S4: 258	
S1: 296	S2: 229	S3: 219	S4: 259	
S1: 291	S2: 230	S3: 219	S4: 259	
S1: 393	
[SENSOR 1] Bent (393) -> Playing 0002.mp3
S2: 230	S3: 219	S4: 258	
S1: 288	
[SENSOR 1] Released
S2: 230	S3: 219	S4: 258	
S1: 289	S2: 230	S3: 219	S4: 258	
S1: 290	S2: 233	S3: 219	S4: 259	
S1: 291	S2: 228	S3: 219	S4: 260	
S1: 291	S2: 253	
[SENSOR 2] Bent (253) -> Playing 0003.mp3
S3: 219	S4: 259	
S1: 291	S2: 226	
[SENSOR 2] Released
S3: 219	S4: 258	
S1: 291	S2: 226	S3: 218	S4: 258	
S1: 290	S2: 227	S3: 218	S4: 258	
S1: 291	S2: 227	S3: 282	
[SENSOR 3] Bent (282) -> Playing 0004.mp3
S4: 259	
S1: 291	S2: 228	S3: 215	
[SENSOR 3] Released
S4: 258	
S1: 292	S2: 228	S3: 216	S4: 447	
[SENSOR 4] Bent (447) -> Playing 0005.mp3

S1: 292	S2: 228	S3: 216	S4: 460	
S1: 292	S2: 228	S3: 252	S4: 390	
S1: 292	S2: 229	S3: 242	S4: 360	
S1: 292	S2: 229	S3: 239	S4: 262	
[SENSOR 4] Released

S1: 292	S2: 229	S3: 230	S4: 254	
S1: 292	S2: 229	S3: 217	S4: 255	
S1: 292	S2: 229	S3: 256	S4: 256	
S1: 293	S2: 229	S3: 216	S4: 256	
S1: 292	S2: 229	S3: 230	S4: 257	
S1: 293	S2: 229	S3: 214	S4: 257	
S1: 293	S2: 229	S3: 216	S4: 257	
S1: 356	
[SENSOR 1] Bent (356) -> Playing 0002.mp3
S2: 229	S3: 216	S4: 257	
S1: 374	S2: 229	S3: 217	S4: 257	
S1: 362	S2: 229	S3: 217	S4: 257	
S1: 356	S2: 229	S3: 218	S4: 258	
S1: 387	S2: 229	S3: 218	S4: 258	
S1: 288	
[SENSOR 1] Released
S2: 230	S3: 219	S4: 258	
S1: 318	S2: 230	S3: 218	S4: 258	
S1: 288	S2: 229	S3: 218	S4: 258	
S1: 322	
[SENSOR 1] Bent (322) -> Playing 0002.mp3
S2: 229	S3: 218	S4: 258	
S1: 306	S2: 230	S3: 218	S4: 258	
S1: 312	S2: 229	S3: 218	S4: 258	
S1: 317	S2: 230	S3: 219	S4: 258	
S1: 326	S2: 229	S3: 218	S4: 258	
S1: 318	S2: 230	S3: 219	S4: 258	
S1: 385	S2: 230	S3: 219	S4: 258	
S1: 285	
[SENSOR 1] Released
S2: 230	S3: 219	S4: 258	
S1: 370	
[SENSOR 1] Bent (370) -> Playing 0002.mp3
S2: 230	S3: 219	S4: 258	
S1: 287	
[SENSOR 1] Released
S2: 230	S3: 219	S4: 258	
S1: 300	S2: 229	S3: 219	S4: 258	
S1: 290	S2: 355	
[SENSOR 2] Bent (355) -> Playing 0003.mp3
S3: 219	S4: 258	
S1: 291	S2: 229	
[SENSOR 2] Released
S3: 219	S4: 258	
S1: 291	S2: 229	S3: 246	S4: 258	
S1: 292	S2: 229	S3: 242	S4: 258	
S1: 292	S2: 229	S3: 273	
[SENSOR 3] Bent (273) -> Playing 0004.mp3
S4: 258	
S1: 292	S2: 230	S3: 230	
[SENSOR 3] Released
S4: 258	
S1: 292	S2: 230	S3: 218	S4: 258	
S1: 293	S2: 230	S3: 219	S4: 382	
[SENSOR 4] Bent (382) -> Playing 0005.mp3

S1: 293	S2: 230	S3: 219	S4: 439	
S1: 292	S2: 230	S3: 219	S4: 385	
S1: 293	S2: 230	S3: 219	S4: 384	
S1: 293	S2: 229	S3: 220	S4: 277	
S1: 293	S2: 229	S3: 220	S4: 376	
S1: 293	S2: 229	S3: 220	S4: 262	
[SENSOR 4] Released

S1: 293	S2: 230	S3: 220	S4: 262	
S1: 293	S2: 230	S3: 220	S4: 315	
[SENSOR 4] Bent (315) -> Playing 0005.mp3

S1: 293	S2: 230	S3: 220	S4: 332	
S1: 293	S2: 230	S3: 220	S4: 357	
S1: 293	S2: 230	S3: 220	S4: 363	
S1: 294	S2: 231	S3: 220	S4: 265	
[SENSOR 4] Released

S1: 293	S2: 230	S3: 220	S4: 293	
[SENSOR 4] Bent (293) -> Playing 0005.mp3

S1: 293	S2: 230	S3: 220	S4: 308	
S1: 294	S2: 230	S3: 220	S4: 331	
S1: 294	S2: 230	S3: 220	S4: 270	
[SENSOR 4] Released

S1: 317	S2: 230	S3: 220	S4: 256	
S1: 327	
[SENSOR 1] Bent (327) -> Playing 0002.mp3
S2: 230	S3: 220	S4: 257	
S1: 326	S2: 230	S3: 220	S4: 257	
S1: 337	S2: 230	S3: 220	S4: 257	
S1: 308	S2: 230	S3: 220	S4: 257	
S1: 346	S2: 230	S3: 220	S4: 258	
S1: 338	S2: 230	S3: 220	S4: 258	
S1: 291	
[SENSOR 1] Released
S2: 230	S3: 220	S4: 258	
S1: 292	S2: 230	S3: 220	S4: 258	
S1: 292	S2: 230	S3: 220	S4: 258	
S1: 292	S2: 230	S3: 220	S4: 258	

S1: 293	S2: 230	S3: 220	S4: 259	
S1: 293	S2: 230	S3: 221	S4: 306	
[SENSOR 4] Bent (306) -> Playing 0005.mp3

S1: 294	S2: 230	S3: 220	S4: 279	
S1: 294	S2: 230	S3: 221	S4: 282	
S1: 294	S2: 230	S3: 220	S4: 252	
[SENSOR 4] Released

S1: 294	S2: 354	
[SENSOR 2] Bent (354) -> Playing 0003.mp3
S3: 221	S4: 253	
S1: 294	S2: 229	
[SENSOR 2] Released
S3: 220	S4: 254	
S1: 294	S2: 258	
[SENSOR 2] Bent (258) -> Playing 0003.mp3
S3: 221	S4: 254	
S1: 294	S2: 330	S3: 221	S4: 255	
S1: 294	S2: 366	S3: 220	S4: 255	
S1: 294	S2: 315	S3: 220	S4: 256	
S1: 294	S2: 290	S3: 221	S4: 256	
S1: 294	S2: 235	S3: 221	S4: 256	
S1: 294	S2: 228	
[SENSOR 2] Released
S3: 221	S4: 256	
S1: 295	S2: 228	S3: 232	S4: 256	
S1: 294	S2: 229	S3: 228	S4: 256	
S1: 300	S2: 229	S3: 220	S4: 256	
S1: 342	
[SENSOR 1] Bent (342) -> Playing 0002.mp3
S2: 356	S3: 220	S4: 256	
S1: 319	S2: 450	
[SENSOR 2] Bent (450) -> Playing 0003.mp3
S3: 220	S4: 256	
S1: 310	S2: 409	S3: 221	S4: 256	
S1: 306	S2: 409	S3: 220	S4: 257	
S1: 319	S2: 448	S3: 220	S4: 257	
S1: 316	S2: 328	S3: 220	S4: 257	
S1: 289	
[SENSOR 1] Released
S2: 229	
[SENSOR 2] Released
S3: 221	S4: 256	
S1: 291	S2: 230	S3: 221	S4: 257	
S1: 291	S2: 230	S3: 221	S4: 257	
S1: 295	S2: 231	S3: 221	S4: 259	
S1: 295	S2: 231	S3: 221	S4: 259	
Ready: 4 Flex Sensors Active (Audio 0002 - 0005)
S1: 294	S2: 231	S3: 221	S4: 259	
S1: 295	S2: 230	S3: 222	S4: 258	
S1: 295	S2: 231	S3: 221	S4: 259	
S1: 295	S2: 231	S3: 221	S4: 259	
S1: 295	S2: 231	S3: 221	S4: 259	
S1: 295	S2: 231	S3: 221	S4: 259	
S1: 295	S2: 231	S3: 221	S4: 259	
S1: 295	S2: 231	S3: 221	S4: 259	
S1: 295	S2: 231	S3: 221	S4: 258	
S1: 295	S2: 231	S3: 221	S4: 258	
S1: 295	S2: 231	S3: 221	S4: 259	
S1: 295	S2: 231	S3: 222	S4: 259	
S1: 294	S2: 231	S3: 221	S4: 259	
S1: 329	
[SENSOR 1] Bent (329) -> Playing 0002.mp3
S2: 231	S3: 222	S4: 258	
S1: 289	
[SENSOR 1] Released
S2: 231	S3: 221	S4: 258	
S1: 290	S2: 231	S3: 221	S4: 259	
S1: 291	S2: 231	S3: 330	
[SENSOR 3] Bent (330) -> Playing 0004.mp3
S4: 259	
S1: 291	S2: 231	S3: 221	
[SENSOR 3] Released
S4: 258	
S1: 292	S2: 367	
[SENSOR 2] Bent (367) -> Playing 0003.mp3
S3: 221	S4: 259	
S1: 292	S2: 230	S3: 221	S4: 258	
S1: 292	S2: 230	S3: 221	S4: 283	
S1: 292	S2: 230	S3: 222	S4: 291	
[SENSOR 4] Bent (291) -> Playing 0005.mp3

S1: 293	S2: 230	S3: 221	S4: 257	
[SENSOR 4] Released

S1: 292	S2: 230	S3: 221	S4: 256	
S1: 326	
[SENSOR 1] Bent (326) -> Playing 0002.mp3
S2: 231	S3: 222	S4: 257	
S1: 344	S2: 231	S3: 221	S4: 257	
S1: 324	S2: 231	S3: 221	S4: 258	
S1: 292	
[SENSOR 1] Released
S2: 231	S3: 221	S4: 258	
S1: 292	S2: 231	S3: 222	S4: 258	
S1: 293	S2: 231	S3: 221	S4: 258	
S1: 293	S2: 231	S3: 222	S4: 259	
S1: 347	
[SENSOR 1] Bent (347) -> Playing 0002.mp3
S2: 231	S3: 222	S4: 259	
S1: 330	S2: 231	S3: 221	S4: 258	
S1: 326	S2: 231	S3: 221	S4: 259	
S1: 292	
[SENSOR 1] Released
S2: 231	S3: 221	S4: 259	
S1: 345	
[SENSOR 1] Bent (345) -> Playing 0002.mp3
S2: 231	S3: 222	S4: 259	
S1: 321	S2: 231	S3: 221	S4: 259	
S1: 351	S2: 231	S3: 221	S4: 259	
S1: 295	
[SENSOR 1] Released
S2: 231	S3: 222	S4: 259	
S1: 293	S2: 231	S3: 221	S4: 259	
S1: 293	S2: 230	S3: 222	S4: 259	
S1: 294	S2: 318	S3: 221	S4: 259	
S1: 294	S2: 232	S3: 222	S4: 259	
S1: 294	S2: 227	
[SENSOR 2] Released
S3: 222	S4: 259	
S1: 294	S2: 229	S3: 222	S4: 259	
S1: 294	S2: 230	S3: 287	
[SENSOR 3] Bent (287) -> Playing 0004.mp3
S4: 259	
S1: 294	S2: 230	S3: 238	S4: 259	
S1: 294	S2: 230	S3: 246	S4: 259	
S1: 294	S2: 230	S3: 218	
[SENSOR 3] Released
S4: 259	
S1: 294	S2: 230	S3: 219	S4: 304	
[SENSOR 4] Bent (304) -> Playing 0005.mp3

S1: 295	S2: 230	S3: 220	S4: 304	
S1: 295	S2: 230	S3: 220	S4: 295	
S1: 294	S2: 230	S3: 220	S4: 257	
[SENSOR 4] Released

S1: 294	S2: 230	S3: 241	S4: 257	
S1: 295	S2: 231	S3: 285	
[SENSOR 3] Bent (285) -> Playing 0004.mp3
S4: 258	
S1: 295	S2: 267	
[SENSOR 2] Bent (267) -> Playing 0003.mp3
S3: 220	
[SENSOR 3] Released
S4: 258	
S1: 292	S2: 273	S3: 221	S4: 258	
S1: 295	S2: 262	S3: 220	S4: 259	
S1: 295	S2: 230	S3: 221	S4: 259	
S1: 295	S2: 230	S3: 221	S4: 293	
[SENSOR 4] Bent (293) -> Playing 0005.mp3

S1: 295	S2: 230	S3: 221	S4: 272	
S1: 295	S2: 230	S3: 221	S4: 310	
S1: 295	S2: 230	S3: 221	S4: 326	
S1: 295	S2: 230	S3: 221	S4: 331	
S1: 295	S2: 231	S3: 222	S4: 269	
[SENSOR 4] Released

S1: 295	S2: 231	S3: 221	S4: 317	
[SENSOR 4] Bent (317) -> Playing 0005.mp3

S1: 295	S2: 231	S3: 231	S4: 260	
[SENSOR 4] Released

S1: 295	S2: 231	S3: 227	S4: 258	
S1: 295	S2: 231	S3: 218	S4: 258	
S1: 295	S2: 231	S3: 219	S4: 259	
S1: 295	S2: 231	S3: 219	S4: 259	
S1: 295	S2: 231	S3: 220	S4: 259	
S1: 295	S2: 231	S3: 220	S4: 259	
S1: 295	S2: 231	S3: 220	S4: 259	

*/
