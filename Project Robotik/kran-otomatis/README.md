# 💧 Keran Otomatis (Automatic Faucet) dengan Arduino

Proyek keran otomatis nirkontak (contactless) menggunakan Arduino, Sensor Obstacle (Infrared), Katup Solenoid, dan dilengkapi dengan **Saklar Manual** serta **Lampu Indikator**.

## ⚙️ Komponen yang Dibutuhkan

* **1x** Arduino Uno / Nano
* **1x** Sensor Penghalang (Obstacle Sensor) - Tipe Infrared (IR)
* **1x** Katup Solenoid (Solenoid Valve) - Sesuaikan tegangan (5V/12V)
* **1x** Modul Relay 1 Channel (untuk mengontrol Solenoid)
* **1x** **Push Button (Saklar Tekan) Manual**
* **1x** **LED Indikator**
* **1x** **Resistor 220 Ohm** (untuk LED)
* **1x** Sumber Daya Eksternal (jika Solenoid 12V)
* Kabel Jumper

## 🔌 Diagram Pengkabelan (Wiring)

1.  **Sensor Obstacle $\rightarrow$ Arduino:**
    * VCC $\rightarrow$ 5V, GND $\rightarrow$ GND, OUT $\rightarrow$ **Pin Digital 7**

2.  **Modul Relay $\rightarrow$ Arduino:**
    * IN $\rightarrow$ **Pin Digital 9**

3.  **Saklar Manual (Push Button) $\rightarrow$ Arduino:**
    * Satu kaki $\rightarrow$ **Pin Digital 2**
    * Kaki lainnya $\rightarrow$ 5V
    * **Tambahkan Resistor Pull-Down** 10k Ohm dari Pin Digital 2 ke GND agar saat saklar tidak ditekan, pin membaca LOW (0).

4.  **LED Indikator $\rightarrow$ Arduino:**
    * Kaki panjang (Anoda) $\rightarrow$ Resistor 220 Ohm $\rightarrow$ **Pin Digital 10**
    * Kaki pendek (Katoda) $\rightarrow$ GND

5.  **Katup Solenoid:**
    * Hubungkan Solenoid ke terminal Relay (NO dan COM) untuk dikontrol oleh Pin 9.

## 💻 Kode Program

File utama: `keran_otomatis/keran_otomatis.ino`