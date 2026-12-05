
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// Arduino RX = 10, TX = 11
SoftwareSerial mySerial(10, 11);

DFRobotDFPlayerMini player;

void setup()
{
  Serial.begin(9600);
  mySerial.begin(9600);

  Serial.println("DFPlayer Mini Testing...");

  delay(1500);

  if (!player.begin(mySerial))
  {
    Serial.println("DFPlayer connection failed!");
    Serial.println("Check wiring and SD card.");

    while (true)
    {
      delay(1000);
    }
  }

  Serial.println("DFPlayer connected successfully!");

  player.volume(29);

  Serial.println("Enter a number:");
  Serial.println("1 - Hello");
  Serial.println("2 - Thank You");
  Serial.println("3 - Please Help Me");
}

void loop()
{
  if (Serial.available())
  {
    char command = Serial.read();

    if (command == '1')
    {
      player.playMp3Folder(1);
      Serial.println("Playing Hello");
    }

    else if (command == '2')
    {
      player.playMp3Folder(2);
      Serial.println("Playing Thank You");
    }

    else if (command == '3')
    {
      player.playMp3Folder(3);
      Serial.println("Playing Please Help Me");
    }
  }
}
