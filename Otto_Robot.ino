#include <Servo.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>
#include <Wire.h>
<
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---  EKRAN AYARLARI (A4-SDA, A5-SCL) ---
#define  SCREEEN_WIDTH 128
#define  SCREEEN_HEIGHT 64
Adafruit_SSD1306 display (SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ---  MP3 AYARLARI  (D10-RX, D11-TX)
SoftwareSerial mp3serial (10, 11);
DFRobotDFPlayerMini mp3_player;


// ---  BLUETOOTH AYARLARI (D6-RX,  D7-TX) ---
SoftwareSerial bluetooth (6,7);
 
// ---  SERVO AYARLARI (D2-D3-D4-D5) ---
Servo solBacak, sagBacak, solAyak,  sagAyak;

//Kalibrasyon
int trimSolBacak = 0;
int trimSagBacak = 0;
int trimSolAyak = 0;
int trimSagAyak = 0;

void setup()  {
  Serial.begin(9600);

  //1.  EKRAN BAŞLAT
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))  {
    Serial.println(F("Ekran Hatasi"));
 }
 display.clearDisplay();
 drawSmile();


 // 2. MP3 BAŞLAT

 mp3Serial.begin(9600);
 if(!mp3_player.begin(mp3Serial)){
  Serial.println(F("MP3 Baglanamadi!"));
 } else {
  mp3_player.volume(25);
  delay(500);

 }

 //3.BLUETOOTH VE SERVO 
 bluetooth.begin(9600);

 solBacak.attach(2)
 sagBacak.attach(3);
 solAyak.attach(4);
 sagAyak.attach(5);

 hazirOl();
 bluetooth.listen();
}

void loop(){
  if (bluetooth.available())  {
    char veri = bluetooth.read();

    // -- KOMUT 1: SESSİZ İLERİ YÜRÜ ---
    if (veri == '1')  {
      mp3_player.stop();
      drawHappy();
      ileriYuru();

    }
  
  // --- KOMUT 1: SESSİZ GERİ GİT ---
  else if (veri == '2')  {
    mp3_player.stop();
    drawSuprised();

    // DÜZELTME BURADA YAPILDI:
    // KARTINDA 0006 yoktu, yerine 0001 var onu çaldırıyoruz.
    // Eğer 0006 yüklersen buray 6 yap.
    // mp3_play(1); // şimdilik iptal, sessiz geri gitsin .

    geriYuru();
  }

  // --- KOMUT 3: SESSİZ DANS ET ---
  else if (veri == '3') {
    mp3_player.stop();
    drawSinging();
    dansEt();

  }


// --- KOMUT4: SADECE MÜZİK (HAREKET YOK) ---
else if (veri == '4') {
  hazirol();
  drawSinging();

  mp3_player.volume(25);
  delay(50);

  // Senin kartındaki 0005.mp3 dosyasını çalar
  mp3_player.play(5);

  bluetooth.listen();
}

// --- KOMUT 5 s: HEPSİNİ DURDUR ---
 else if (veri == 's'){
  mp3_player.stop();
  hazirol();
  drawSmile();
  bluetooth.listen();


}

// --- HAREKET FONKSİYONLARI ---

void hazirol (){
  solBacak.write(90 + trimSolBacak);
  sagBacak.write(90 + trimSagBacak);
  solAyak.rite(90 + trimSolAyak);
  sagAyak.write(90+ trimSagAyak);
}
void ileriYuru(){
  for(int i=0; i<3;  i++){
     solAyak.write(110);  sagAyak.write(110); delay (150);
     solBacak.write(120);  sagBacak.write(120); delay (150);
     solAyak.write(90);  sagAyak.write(90); delay (150);
     solAyak.write(70);  sagAyak.write(70); delay (150);
     solBacak.write(60);  sagBacak.write(60)); delay (150);

 }
 hazirol();
}
void geriYuru(){
  for(int i=0; i<3; i++)  {
    solAyak.write(110); sagAyak.write(110); delay(150);
    solBacak.write(60); sagBacak.write(60); delay(150);
    solAyak.write(90); sagAyak.write(90); delay(150);
    solAyak.write(70); sagAyak.write(70); delay(150);
    solBacak.write(120); sagBacak.write(120); delay(150);
    solAyak.write(90); sagAyak.write(90); delay(150);

  }
  hazirol();
}

void dansEt(){
  hazirol();
  delay(100);
  for ( int i=0  i<4; i++)  {

    solAyak.Write(120); sagAyak.write(120); delay(250);
    solAyak.Write(90); sagAyak.write(90); delay(100);
    solAyak.Write(60); sagAyak.write(60); delay(250);
    solAyak.Write(90); sagAyak.write(90); delay(100);
    bluetooth.listen();

  }
  hazirol();

}
// --- EKRAN ÇİZİMLERİ ---

void drawSmile(){
  display.clearDisplay();
  display.fillCircle(40, 20, 5, SSD1306_WHİTE);
  display.fillCircle(88, 20, 5, SSD1306_WHİTE);
  display.drawline(50, 45, 78, 45, SSD1306_WHİTE);
  display.display();
  
}

void drawHappy(){
  display.clearDisplay();
  display.drawline(30, 20, 40, 10, SSD1306_WHİTE); display.drawline(40, 10, 50, 20, SSD1306_WHITE);
  display.drawline(78, 20, 88, 10, SSD1306_WHİTE); display.drawline(88, 10, 98, 20, SSD1306_WHITE);
  display.fillCircle(65, 45, 10, SSD1306_WHİTE);
  display.fillCircle(64, 40, 10, SSD1306_BLACK);
  display.display();
}

void drawSurprised() {
  display.clearDisplay();
  display.fillcircle(40, 20, 8, SSD1306_WHİTE);
  display.fillCircle(88, 20, 8, SSD1306_WHİTE);
  display.drawCircle(64, 50, 6, SSD1306_WHİTE);
  display.display();

  void drawSinging() {
    display.clearDisplay();
  display.fillcircle(40, 20, 5, SSD1306_WHİTE);
  display.fillCircle(88, 20, 5, SSD1306_WHİTE);
  display.fillCircle(64, 48, 12, SSD1306_WHİTE);
  display.display();


  }



}
  





































