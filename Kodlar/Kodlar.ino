#include <LiquidCrystal.h> // LCD pinleri (senin devrene göre)
const int rs = 22, en = 23, d4 = 24, d5 = 25, d6 = 26, d7 = 27;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// Giriş Bileşenleri
const int motorButonPin = 2;
const int emniyetKemerPin = 3;
const int kapiAnahtarPin = 4;
const int sicaklikPin = A0;
const int ldrPin = A1;
const int potansiyometrePin = A2;

// Çıkışlar
const int kirmiziLedPin = 5; // Emniyet kemeri uyarı
const int maviLedPin = 6;    // Far göstergesi
const int sariLedPin = 7;    // Yakıt uyarı
const int rgbLedRPin = 8;    // Kapı uyarısı (Pembe RGB)
const int rgbLedGPin = 9;
const int rgbLedBPin = 10;
const int buzzerPin = 11;
const int motorPin = 12;     // Araç motoru ve klima fanı
const int klimaMotorPin = 13;

// Değişkenler
bool motorCalisiyor = false;
bool emniyetKemerTakili = false;
bool kapiAcik = false;
float sicaklik = 0.0;
int ldrDegeri = 0;
int yakitSeviyesi = 0;
bool yakitSifirMi = false;

const float sicaklikEsik = 25.0;
const int ldrEsik = 250;
const int yakitKritikEsik = 5;
const int yakitUyariEsik = 10;

void setup() {
  // Giriş/Çıkış tanımlamaları
  pinMode(motorButonPin, INPUT_PULLUP);
  pinMode(emniyetKemerPin, INPUT_PULLUP);
  pinMode(kapiAnahtarPin, INPUT_PULLUP);

  pinMode(kirmiziLedPin, OUTPUT);
  pinMode(maviLedPin, OUTPUT);
  pinMode(sariLedPin, OUTPUT);
  pinMode(rgbLedRPin, OUTPUT);
  pinMode(rgbLedGPin, OUTPUT);
  pinMode(rgbLedBPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(motorPin, OUTPUT);
  pinMode(klimaMotorPin, OUTPUT);
Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.print("Sistem Hazir");
  delay(2000);
  lcd.clear();
}

void loop() {
  emniyetKemerTakili = !digitalRead(emniyetKemerPin);
  kapiAcik = !digitalRead(kapiAnahtarPin);
  sicaklik = analogRead(sicaklikPin) * (5.0 / 1023.0) * 100.0; 
  ldrDegeri = analogRead(ldrPin);
  yakitSeviyesi = map(analogRead(potansiyometrePin), 0, 1023, 0, 100);

  if (yakitSeviyesi == 0) { // YAKIT BITTI HERSEYI SONDUR VE DURDUR
    digitalWrite(sariLedPin, LOW);
    lcd.clear();
    lcd.print("Yakit Bitmis");
    lcd.setCursor(0, 1);
    lcd.print("Motor Durdu");
    delay(100);
    motorCalisiyor = false;
    yakitSifirMi = true;
    digitalWrite(motorPin, LOW);
    digitalWrite(klimaMotorPin, LOW);
    digitalWrite(rgbLedRPin, LOW);  
    digitalWrite(rgbLedGPin, LOW);
    digitalWrite(rgbLedBPin, LOW);
  } 
  else if (yakitSeviyesi > 0 && yakitSeviyesi <= yakitKritikEsik) {  // 1-5 arasında LED yanıp sönecek
    digitalWrite(sariLedPin, HIGH);
    delay(100);
    digitalWrite(sariLedPin, LOW);
    delay(100);
    lcd.clear();
    lcd.print("Yakit Cok Az: ");
    lcd.setCursor(0, 1);
    lcd.print(yakitSeviyesi);
    delay(400);
    yakitSifirMi=false;
  }
  else if (yakitSeviyesi > yakitKritikEsik && yakitSeviyesi <= yakitUyariEsik) {
    // 6-10 arasında LED sabit yanacak
    digitalWrite(sariLedPin, HIGH);
    lcd.clear();
    lcd.print("Yakit Dusuk - %");
     lcd.print(yakitSeviyesi);
    delay(300);
    yakitSifirMi=false;
  }
  else if (yakitSeviyesi > yakitUyariEsik) {
    // 11 ve üzeri LED kapalı
    digitalWrite(sariLedPin, LOW);
    yakitSifirMi=false;
  }

  // Kapı kontrolü
  if (!kapiAcik) {
    // Kapı kapalı olduğunda (switch ucu aşağıya bakıyorsa)
    digitalWrite(rgbLedRPin, LOW);  
    digitalWrite(rgbLedGPin, LOW);
    digitalWrite(rgbLedBPin, LOW);  
    lcd.clear();
    lcd.print("Uyari: Kapi Kapali");
    lcd.setCursor(0, 1);
    lcd.print("Motor Calismaz");
    delay(300);
    motorCalisiyor = false;  // Motor çalışmaz
    digitalWrite(motorPin, LOW);  // Motor kapalı olmalı
  } else {
    // Kapı açık olduğunda (switch ucu yukarı bakıyorsa)
    digitalWrite(rgbLedRPin, HIGH); //pembe
    digitalWrite(rgbLedGPin, LOW);
    digitalWrite(rgbLedBPin, HIGH);

    // Motor butonuna basıldığında ve motor çalışmıyorsa
    if (digitalRead(motorButonPin) == LOW && !motorCalisiyor) {
      if (emniyetKemerTakili) { 
        if(yakitSifirMi) {
          motorCalisiyor = false;
          digitalWrite(motorPin, LOW);  // Motoru durdur
        } else {
          motorCalisiyor = true;
          digitalWrite(motorPin, HIGH);  // Motoru çalıştır
          lcd.clear();
          lcd.print("Motor Calisiyor");
            delay(300);
        }
      } else {
        // Emniyet kemeri takılı değilse
        digitalWrite(kirmiziLedPin, HIGH);  // Kırmızı LED yanmalı
        digitalWrite(buzzerPin, HIGH);  // Buzzer çalmaya başlamalı
        lcd.clear();
        lcd.print("Emniyet Kemeri");
        lcd.setCursor(0, 1);
        lcd.print("Takili Degil!");
          delay(100);
      }
    } else if (digitalRead(motorButonPin) == HIGH && motorCalisiyor) {
      // Eğer motor butonu bırakıldıysa ve motor çalışıyorsa motor durmalı
      motorCalisiyor = false;
      digitalWrite(motorPin, LOW);  // Motoru durdur
      lcd.clear();
      lcd.print("Motor Durdu");
        delay(300);
    }
  }

  // Emniyet kemeri takılı değilse motoru durdur
  if (motorCalisiyor && !emniyetKemerTakili) {
    digitalWrite(kirmiziLedPin, HIGH);  // Kırmızı LED yanmalı
    digitalWrite(buzzerPin, HIGH);  // Buzzer çalmaya başlamalı
    lcd.clear();
    lcd.print("Emniyet Kemeri");
    lcd.setCursor(0, 1);
    lcd.print("Takili Degil!");
      delay(300);
    
    motorCalisiyor = false;
    digitalWrite(motorPin, LOW);  // Motoru durdur
  } else {
    // Kırmızı LED ve buzzer'ı kapat
    digitalWrite(kirmiziLedPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }

  // Sıcaklık kontrolü
 if (yakitSifirMi) {
  digitalWrite(klimaMotorPin, LOW); // Yakıt bitmişse motoru kapat
} else 
{ 
  if (sicaklik > sicaklikEsik) {
  digitalWrite(klimaMotorPin, HIGH); // Sıcaklık 25°C'yi geçtiyse klima motorunu çalıştır
  lcd.clear();

  lcd.print("Klima Acildi");
    delay(100);
} else {
  digitalWrite(klimaMotorPin, LOW); // Sıcaklık 25°C altındaysa klima motorunu kapat
}
  }



  // Sıcaklık kontrolü
 if (yakitSifirMi) {
  digitalWrite(maviLedPin, LOW);
} else 
{ 
  if (ldrDegeri <= ldrEsik) {
    digitalWrite(maviLedPin, HIGH);  // Farlar açık
    lcd.clear();
    lcd.print("Farlar Acik");
    delay(100);
    lcd.clear();
  } else {
    digitalWrite(maviLedPin, LOW);   // Farlar kapalı
    lcd.clear();
    lcd.print("Farlar Kapandi");
    delay(100);
    lcd.clear();  
  }
  }

  delay(100);
}
