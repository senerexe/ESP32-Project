/*
  ESP32 Dino Oyunu (Paralel 1602 LCD, Buton ve Buzzer için ayarlandı)
  - LCD Pinleri: RS(19), E(23), D4(18), D5(17), D6(16), D7(15)
  - Buton Pini: 5
  - Buzzer Pini: 4

  - SÜRÜM 3.0:
    - Oyun mantığı düzeltildi. Oyun artık alt satırda (satır 1) oynanıyor.
    - Zıplama havaya (satır 0) doğru olacak.
    - Çarpışma kontrolü alt satıra (satır 1) göre ayarlandı.
*/

#include <LiquidCrystal.h>

// LCD bağlantı pinlerini ESP32 GPIO'larına göre tanımla
LiquidCrystal lcd(19, 23, 18, 17, 16, 15);

// Diğer bileşenlerin pinleri
const int BUTTON_PIN = 5;
const int BUZZER_PIN = 4;

// Oyun Değişkenleri
byte dino[8] = {
  B00110,
  B01110,
  B01111,
  B10110,
  B11100,
  B01100,
  B01100,
  B01110
};

byte cactus[8] = {
  B00100,
  B01101,
  B01101,
  B11111,
  B11111,
  B00100,
  B00100,
  B00100
};

// YENİ: Dinozor artık alt satırda (satır 1) başlıyor
int dinoPos = 1; // 0 = hava, 1 = yer
int obstaclePos = 15;
int score = 0;
bool gameRunning = false;
int jumpCounter = 0; 

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  lcd.begin(16, 2);
  lcd.createChar(0, dino);
  lcd.createChar(1, cactus);

  lcd.print("ESP32 Dino Oyunu");
  lcd.setCursor(0, 1);
  lcd.print("Basla: Buton");
}

void loop() {
  if (gameRunning) {
    // 1. Buton okuma (Zıplama)
    // YENİ: Sadece yerdeyken (dinoPos == 1) zıpla
    if (digitalRead(BUTTON_PIN) == LOW && dinoPos == 1) {
      dinoPos = 0; // YENİ: Havaya (satır 0) zıpla
      jumpCounter = 3; 
      tone(BUZZER_PIN, 1000, 100); 
    }

    // 2. Oyun karelerini güncelle
    
    // YENİ: Zıplama sayacını yönet
    if (dinoPos == 0) { // YENİ: Eğer havadaysa (satır 0)
      jumpCounter--;
      if (jumpCounter <= 0) {
        dinoPos = 1; // YENİ: Yere (satır 1) indir
      }
    }

    // Engeli hareket ettir
    obstaclePos--;

    // Engel ekran dışına çıkarsa
    if (obstaclePos < 0) {
      obstaclePos = 15;
      score++;
    }

    // 3. Çarpışma kontrolü
    // YENİ: Çarpışma sadece dino yerdeyken (dinoPos == 1) olur
    if (obstaclePos == 0 && dinoPos == 1) {
      gameRunning = false;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Oyun Bitti!");
      lcd.setCursor(0, 1);
      lcd.print("Skor: ");
      lcd.print(score);
      tone(BUZZER_PIN, 500, 500);
      delay(2000);
      
      lcd.clear();
      lcd.print("Yeniden Oyna:");
      lcd.setCursor(0, 1);
      lcd.print("Butona Bas");
      
      score = 0; 
      obstaclePos = 15;
      dinoPos = 1; // YENİ: Oyunu yeniden başlatırken dino'yu yere (satır 1) al
      return; 
    }

    // 4. Ekranı çiz
    lcd.clear();
    lcd.setCursor(0, dinoPos); // Dino'yu çiz (ya 0'da ya 1'de)
    lcd.write(byte(0));

    // YENİ: Engeli alt satıra (satır 1) çiz
    lcd.setCursor(obstaclePos, 1); 
    lcd.write(byte(1));
    
    // Skoru yaz (skoru üst satıra alalım daha iyi görünür)
    lcd.setCursor(13, 0); 
    lcd.print("S:");
    lcd.print(score);

    // Dinamik Oyun Hızı
    int gameDelay = 150 - (score * 5); 
    if (gameDelay < 80) {
      gameDelay = 80; 
    }
    delay(gameDelay);

  } else {
    // Oyun çalışmıyorsa
    if (digitalRead(BUTTON_PIN) == LOW) {
      gameRunning = true;
      tone(BUZZER_PIN, 800, 150); 
      delay(200); 
    }
  }
}