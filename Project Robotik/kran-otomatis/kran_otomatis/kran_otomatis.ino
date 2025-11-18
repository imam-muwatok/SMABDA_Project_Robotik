// =======================================================
// PROYEK KERAN OTOMATIS ARDUINO VERSI 2.0
// Dengan Sensor Obstacle, Saklar Manual, dan Lampu Indikator
// =======================================================

// Definisikan Pin Kontrol
#define SENSOR_PIN        7  // Sensor Obstacle OUT
#define MANUAL_SWITCH_PIN 2  // Push Button Manual
#define SOLENOID_PIN      9  // Kontrol Relay Solenoid
#define INDICATOR_LED_PIN 10 // Lampu Indikator

// Sensor Obstacle umumnya aktif LOW:
// LOW = Objek Terdeteksi (Ada Tangan)
// HIGH = Tidak Ada Objek (Tidak Ada Tangan)

// Asumsi Saklar Manual menggunakan Resistor Pull-Down:
// LOW = Saklar Tidak Ditekan
// HIGH = Saklar Ditekan

void setup() {
  // Atur semua pin kontrol output
  pinMode(SOLENOID_PIN, OUTPUT);
  pinMode(INDICATOR_LED_PIN, OUTPUT);

  // Atur pin input
  pinMode(SENSOR_PIN, INPUT);
  pinMode(MANUAL_SWITCH_PIN, INPUT); 
  
  // Pastikan semuanya dimulai dalam posisi OFF
  digitalWrite(SOLENOID_PIN, LOW);
  digitalWrite(INDICATOR_LED_PIN, LOW);
  
  Serial.begin(9600);
  Serial.println("Sistem Keran Otomatis Aktif. Pin 9: Solenoid, Pin 10: LED");
}

void loop() {
  // 1. Baca input dari sensor dan switch
  int statusSensor = digitalRead(SENSOR_PIN);
  int statusSwitch = digitalRead(MANUAL_SWITCH_PIN);
  
  // Variabel untuk menentukan apakah air harus mengalir (solenoid ON)
  boolean airHarusMengalir = false;

  // Logika 1: Otomatis (Sensor Obstacle)
  // Jika sensor mendeteksi tangan (status LOW)
  if (statusSensor == LOW) {
    airHarusMengalir = true;
  }
  
  // Logika 2: Manual (Saklar Tekan)
  // Jika saklar manual ditekan (status HIGH)
  if (statusSwitch == HIGH) {
    airHarusMengalir = true;
  }

  // 2. Terapkan hasil logika ke Solenoid dan LED Indikator
  if (airHarusMengalir) {
    // Solenoid BUKA (Tarik pin solenoid, air mengalir)
    digitalWrite(SOLENOID_PIN, HIGH);
    // Lampu Indikator NYALA
    digitalWrite(INDICATOR_LED_PIN, HIGH);
    Serial.println("Status ON (Air Mengalir)");
    
  } else {
    // Solenoid TUTUP (Air berhenti)
    digitalWrite(SOLENOID_PIN, LOW);
    // Lampu Indikator MATI
    digitalWrite(INDICATOR_LED_PIN, LOW);
    Serial.println("Status OFF (Air Berhenti)");
  }
  
  // Jeda singkat
  delay(10); 
}