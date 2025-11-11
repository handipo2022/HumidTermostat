

#include "DHT.h"  //library DHT11
#include "Arduino.h"
#include <Wire.h>
#include <uRTCLib.h> //library ds3231
#include <MD_Parola.h> //library dotmatrix
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <EEPROM.h>
#include <DFRobotDFPlayerMini.h>
#define BT Serial1  // Use Serial1 for HC-05 on Mega (RX HC05 <--> TX1=18, TX HC05 <--> RX1=19)
//define pin and type dotmatrix
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 7
#define CLK_PIN   52
#define DATA_PIN  51
#define CS_PIN    53


//DFRobot

#define dfSS Serial2
DFRobotDFPlayerMini DFP;
//pin for DHT11
#define DHTPIN 7
#define DHTTYPE DHT11
char command;
//declare used variables
float h, t;
char hbuff[6];
char tbuff[6];
char buffer[100];
char songtrack[30];
char trackbuff[4];
int track;
uRTCLib rtc(0x68, 2); //type 2 = DS3231

char daysOfTheWeek[7][12] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"}; //enum days

char jam[5];
char menit[5];
char detik[5];
char tahun[5];
char bulan[5];
char tanggal[5];
char hari[5];
char timebuffer[50];
int speed;
// Hardware SPI connection
MD_Parola P = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

//DHT11
DHT dht(DHTPIN, DHTTYPE);


//RTC DS3231 read
void displayTime() {
  rtc.refresh();
  itoa(rtc.hour(), jam, 10);
  itoa(rtc.minute(), menit, 10);
  itoa(rtc.second(), detik, 10);
  itoa(rtc.day(), tanggal, 10);
  itoa(rtc.month(), bulan, 10);
  itoa(rtc.year(), tahun, 10);

  strcpy(timebuffer, " ");
  strcpy(timebuffer, jam);
  strcat(timebuffer, ":");
  strcat(timebuffer, menit);
  strcat(timebuffer, ":");
  strcat(timebuffer, detik);

  strcat(timebuffer, " ");
  strcat(timebuffer, tanggal);
  strcat(timebuffer, "/");
  strcat(timebuffer, bulan);
  strcat(timebuffer, "/");
  strcat(timebuffer, tahun);
  strcpy(hari, daysOfTheWeek[rtc.dayOfWeek() - 1]);
  strcat(timebuffer, " ");
  strcat(timebuffer, hari);
}

//DHT11 reading
void readTempHumid() {
  h = dht.readHumidity();
  t = dht.readTemperature();
  dtostrf(h, 3, 0, hbuff);
  dtostrf(t, 3, 0, tbuff);
  strcpy(buffer, "Humid:");
  strcat(buffer, hbuff);
  strcat(buffer, "%");
  strcat(buffer, " Temp:");
  strcat(buffer, tbuff);
  strcat(buffer, "\xB0");
  strcat(buffer, "C");

}

String hasilbaca;
String cmdid;
String tempstr1, tempstr2;
int lenstr1 = 0;
int lenstr3 = 0;
char buffertext[200];
char tempbuff[200];
int addrteks = 2;
int flag = 0;
int addrflag = 0;
int flagret = 0;
int alarmHour = -1;
int alarmMinute = -1;
int alarmSound = 29;
bool alarmSet = false;
bool alarmTriggered = false;
String trackStr;


void displayTrackInfo(int trackNum) {
  dtostrf(trackNum, 3, 0, trackbuff);
  strcpy(songtrack, "Song track ");
  strcat(songtrack, trackbuff);
  if (P.displayAnimate()) {
    P.displayScroll(songtrack, PA_LEFT, PA_SCROLL_LEFT, speed);
  }
}


void speak(int fileNumber) {
  DFP.playMp3Folder(fileNumber);
  delay(2000);
}

void speakHour(int hour) {
  if (hour == 0) {
    speak(21); // "nol"
  } else if (hour <= 19) {
    speak(hour);
  } else {
    speak(2);       // "dua"
    speak(26);      // "puluh"
    speak(hour % 10);
  }
}

void speakMinute(int minute) {
  if (minute == 0) {
    speak(21); // "nol"
  } else if (minute == 30) {
    speak(3);  // "tiga"
    speak(26); // "puluh"
  }
}

void timeToSpeech() {
  static int lastSpokenMinute = -1;  // Tracks last minute spoken

  int currentMinute = rtc.minute();

  if (currentMinute == 0 || currentMinute == 30) {
    if (currentMinute != lastSpokenMinute) {
      speak(27); // "saat ini"
      speak(25); // "pukul"
      speakHour(rtc.hour());
      speak(23); // "lebih"
      speakMinute(currentMinute);
      speak(24);//"menit"

      lastSpokenMinute = currentMinute; // Update tracker
    }
  } else {
    lastSpokenMinute = -1; // Reset when outside 0 or 30
  }
}
void setup() {
  Serial.begin(115200);
  //init DFRobot
  dfSS.begin(9600);
  Serial.println("Initializing DFPlayer module ...");
  if (!DFP.begin(dfSS)) { //if comm with DFRobot not started
    Serial.println("Fail initialize DFPLAYER module ... ");
    while (true); //do looping
  }
  Serial.println("Initialize success !! "); //success built comm


  int currentSetVolume = EEPROM.read(201);//address eeprom for save volume set
  if (currentSetVolume > 30 || currentSetVolume < 5) { //30 is max.volume can be set for dfrobot mini player
    DFP.volume(15);//set midrange volume
  } else {
    DFP.volume(currentSetVolume);
  }

  //read set of scrolling speed value
  speed = EEPROM.read(202);

  // DFP.EQ(0);
  //init rtc
  URTCLIB_WIRE.begin();
  //rtc.set(0, 19, 12, 3, 11, 11, 25);//second, minute, hour, dayOfWeek, dayOfMonth, month, year
  //init dht
  dht.begin();
  //init bluetooth
  BT.begin(9600);
  //init dotmatrix (parola library)
  P.begin();


}
void loop() {

  if (BT.available() > 0) {
    hasilbaca = BT.readString();
    lenstr1 = hasilbaca.length();
    cmdid =  hasilbaca.substring(0, 4);
    tempstr1 = hasilbaca.substring(4, lenstr1 - 2);

    if (cmdid != "alar" && cmdid != "play" && cmdid != "time" && cmdid != "volu" && cmdid != "sped") {

      tempstr1.toCharArray(buffertext, lenstr1);
      EEPROM.write(1, lenstr1); //save length of buffertext
      addrteks = 2; //address eeprom start for saving buffertext

      for (int i = 0; i < lenstr1; i++) {
        EEPROM.write(addrteks, buffertext[i]);
        addrteks += 1; //next address in eeprom saving buffertext chars
      }
    }
    if (cmdid == "jam!") {
      flag = 1;  //display jam
      EEPROM.write(addrflag, flag);
    }
    if (cmdid == "time") {
      int setsecond = (tempstr1.substring(0, 2)).toInt();
      int setminute = (tempstr1.substring(2, 4)).toInt();
      int sethour = (tempstr1.substring(4, 6)).toInt();
      int setday = (tempstr1.substring(6, 8)).toInt();
      int setdate = (tempstr1.substring(8, 10)).toInt();
      int setmonth = (tempstr1.substring(10, 12)).toInt();
      int setyear = (tempstr1.substring(12, 14)).toInt();
      rtc.set(setsecond, setminute, sethour, setday, setdate, setmonth, setyear); //ex: time03211503111225 ==> time set 15:21:03 (HH:MM:dd), date set 11/12/2025 (dd/MM/YY)
      delay(200);
    }
    if (cmdid == "sped") { //sped090 --> refer to scrolling speed set to 90 (number is 3 digit)
      speed = (tempstr1.substring(0, 3)).toInt();
      EEPROM.write(202, speed);//update scroll speed value

    }
    if (cmdid == "suhu") {
      flag = 2;  //display suhu & humid
      EEPROM.write(addrflag, flag);
    }
    if (cmdid == "teks") {
      flag = 3;  //display scrolling text
      EEPROM.write(addrflag, flag);
    }
    if (cmdid == "alar") {
      // Example command: "alar073029" sets alarm at 07:30, alarm sound kode 29 (29 until 31)
      alarmHour = (tempstr1.substring(0, 2)).toInt();
      alarmMinute = (tempstr1.substring(2, 4)).toInt();
      alarmSound = (tempstr1.substring(4, 6)).toInt();
      alarmSet = true;
      alarmTriggered = false;
      EEPROM.write(203, alarmHour);
      EEPROM.write(204, alarmMinute);
      EEPROM.write(205, alarmSound);
      EEPROM.write(206, alarmTriggered);
      EEPROM.write(207, alarmSet);

    }
    if (cmdid == "play") {
      flag = 4;
      EEPROM.write(addrflag, flag);
      trackStr = tempstr1.substring(0, lenstr1 - 2);
      DFP.playMp3Folder(trackStr.toInt());
      
    }
    if (cmdid == "next") {
      DFP.next();
      delay(500);
      memset(trackbuff, 0, sizeof(trackbuff));
      memset(songtrack, 0, sizeof(songtrack));
      flag = 5;
      EEPROM.write(addrflag, flag);
      if (track > 80) {
        track = 80;
      }
      else {
        track++;
      }

    }
    if (cmdid == "prev") {
      DFP.previous();
      delay(500);
      memset(trackbuff, 0, sizeof(trackbuff));
      memset(songtrack, 0, sizeof(songtrack));
      flag = 6;
      EEPROM.write(addrflag, flag);
      if (track < 1) {
        track = 1;
      } else {
        track--;
      }
    }
    if (cmdid == "stop") {
      DFP.stop();
      delay(500);
      memset(trackbuff, 0, sizeof(trackbuff));
      memset(songtrack, 0, sizeof(songtrack));
      flag = 7;  //display suhu & humid
      EEPROM.write(addrflag, flag);
    }
    if (cmdid == "paus") {
      DFP.pause();
      delay(500);
      memset(trackbuff, 0, sizeof(trackbuff));
      memset(songtrack, 0, sizeof(songtrack));
      flag = 8;  //display suhu & humid
      EEPROM.write(addrflag, flag);

    }
    if (cmdid == "star") {
      DFP.start();
      delay(500);
    }
    if (cmdid == "volu") {
      int volume = (tempstr1.substring(0, 2)).toInt();
      if (volume > 30 || volume < 5) {
        DFP.volume(15);
      }
      else {
        DFP.volume(volume);
      }
      EEPROM.write(201, volume); //update volume value saved in eeprom

    }
    if (cmdid == "mute") {
      DFP.volume(0);
      delay(500);
    }


  }

  if (BT.available() == 0) {
    lenstr3 = EEPROM.read(1);//retrieve length of buffertext
    addrteks = 2; //reset address
    for (int t = 0; t < 199; t++) {
      buffertext[t] = ' ';
    }
    int indeks = 0;
    for (int k = addrteks; k < lenstr3; k++) {
      buffertext[indeks] = EEPROM.read(k);
      indeks += 1;
    }
    flagret = EEPROM.read(addrflag);
    switch (flagret) {
      case 1: {
          displayTime();
          timeToSpeech();
          if (P.displayAnimate()) {
            P.displayScroll(timebuffer, PA_LEFT, PA_SCROLL_LEFT, speed);
          };
          break;
        }
      case 2: {
          if (P.displayAnimate()) {//animation finish if return true
            readTempHumid();//update temp and humid reading
            P.displayScroll(buffer, PA_LEFT, PA_SCROLL_LEFT, speed);
          };
          break;
        }
      case 3: {
          if (P.displayAnimate()) {
            P.displayScroll(buffertext, PA_LEFT, PA_SCROLL_LEFT, speed);
          };
          break;
        }
      case 4: {
          track = trackStr.toInt();
          displayTrackInfo(track);
          break;
        }
      case 5: {
          displayTrackInfo(track);          // Show next track info
          break;
        }
      case 6: {
          displayTrackInfo(track);          // Show next track info
          break;
        }
      case 7: {
          if (P.displayAnimate()) {
            P.displayScroll("Stop", PA_LEFT, PA_SCROLL_LEFT, speed);
          };
          break;
        }
      case 8: {
          if (P.displayAnimate()) {
            P.displayScroll("Paused", PA_LEFT, PA_SCROLL_LEFT, speed);
          };
          break;
        }
      case 9: {
          if (P.displayAnimate()) {
            P.displayScroll("Muted", PA_LEFT, PA_SCROLL_LEFT, speed);
          };
          break;
        }


      default: break;
    }


    alarmTriggered = EEPROM.read(206);
    alarmSet = EEPROM.read(207);
    Serial.println(alarmTriggered);
    if (alarmSet && alarmTriggered) {
      rtc.refresh();
      alarmHour = EEPROM.read(203);
      alarmMinute = EEPROM.read(204);
      alarmSound = EEPROM.read(205);

      if (rtc.minute() != alarmMinute) {
        alarmTriggered = false;
        EEPROM.write(206, alarmTriggered);
      }
    }
    if (alarmSet && !alarmTriggered) {
      rtc.refresh();
      alarmHour = EEPROM.read(203);
      alarmMinute = EEPROM.read(204);
      alarmSound = EEPROM.read(205);

      if (rtc.hour() == alarmHour && rtc.minute() == alarmMinute) {
        alarmTriggered = true;
        EEPROM.write(206, alarmTriggered);
        DFP.playMp3Folder(alarmSound); // Play /mp3/029.mp3
        
      }
    }
  }
}
