#include <Servo.h> 

// --- 1. Definisi Pin ---
const int PIN_RAIN_SENSOR = 2; // Output Digital dari Rain Sensor (DO)
const int PIN_LDR = A0;      // Output Analog dari LDR
const int PIN_SERVO = 9;     // Pin PWM untuk Servo
const int PIN_LED_SIANG = 13; // LED Hijau (Buka)
const int PIN_LED_MALAM = 12; // LED Merah (Tutup)

// --- 2. Variabel Servo & Threshold ---
Servo myservo; // Membuat objek Servo
const int POSISI_BUKA = 0;   // Sudut servo saat jemuran BUKA (Sesuaikan!)
const int POSISI_TUTUP = 90; // Sudut servo saat jemuran TUTUP (Sesuaikan!)

// Nilai yang dibaca A0 saat kondisi SIANG harus LEBIH BESAR dari nilai ini.
// HARUS Disesuaikan/Dikalibrasi di lokasi Anda.
const int AMBANG_BATAS_LDR = 400; 

void setup() {
  Serial.begin(9600);
  
  // Setup Mode Pin
  pinMode(PIN_RAIN_SENSOR, INPUT);
  pinMode(PIN_LED_SIANG, OUTPUT);
  pinMode(PIN_LED_MALAM, OUTPUT);
  
  // Hubungkan objek servo ke pin
  myservo.attach(PIN_SERVO); 
  
  // Posisi awal saat startup (diasumsikan tertutup)
  myservo.write(POSISI_TUTUP); 
  
  Serial.println("Sistem Jemuran Otomatis Aktif. Kalibrasi LDR: > 400 = Siang.");
}

void loop() {
  // --- 3. Pembacaan Sensor ---
  int nilaiLDR = analogRead(PIN_LDR);
  // Rain Sensor Digital (LOW = Hujan terdeteksi)
  int statusHujanDigital = digitalRead(PIN_RAIN_SENSOR); 

  // Tentukan Status (Boolean)
  bool isSiang = (nilaiLDR > AMBANG_BATAS_LDR);
  bool isHujan = (statusHujanDigital == LOW);

  // --- 4. Logika Kontrol Servo & Indikator ---
  
  // KONDISI 1: SIANG dan TIDAK HUJAN (AMAN)
  if (isSiang && !isHujan) {
    myservo.write(POSISI_BUKA); // Perintah BUKA
    
    // Indikator Hijau
    digitalWrite(PIN_LED_SIANG, HIGH);
    digitalWrite(PIN_LED_MALAM, LOW);
    
    Serial.print("☀️ BUKA. Siang (LDR: ");
    Serial.print(nilaiLDR);
    Serial.println(") dan Kering.");
    
  } 
  // KONDISI 2: MALAM atau HUJAN (BAHAYA/TUTUP)
  else {
    myservo.write(POSISI_TUTUP); // Perintah TUTUP
    
    // Indikator Merah
    digitalWrite(PIN_LED_SIANG, LOW);
    digitalWrite(PIN_LED_MALAM, HIGH);
    
    if (isHujan) {
        Serial.print("🌧️ TUTUP. HUJAN Terdeteksi!");
    } else {
        Serial.print("🌙 TUTUP. Malam Hari (LDR: ");
        Serial.print(nilaiLDR);
        Serial.println(").");
    }
  }

  // Debugging log
  Serial.print(" [Status Hujan Digital (D2): ");
  Serial.print(statusHujanDigital);
  Serial.print(" | Posisi Servo Saat Ini: ");
  Serial.print(myservo.read());
  Serial.println(" derajat]");
  
  delay(2000); // Jeda 2 detik sebelum pengulangan
}