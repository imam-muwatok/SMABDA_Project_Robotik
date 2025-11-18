# 🧺 Sistem Jemuran Otomatis 🌧️ (Auto-Tutup Anti-Hujan & Malam)

[![Build Status](https://img.shields.io/badge/Status-Prototype-blue)](https://github.com/yourusername/Arduino-Jemuran-Otomatis)
[![License](https://img.shields.io/badge/License-MIT-green)](https://github.com/yourusername/Arduino-Jemuran-Otomatis/LICENSE)

## 🌟 Ikhtisar Proyek

Proyek ini adalah solusi berbasis **Arduino Uno** untuk mengotomatisasi proses buka dan tutup jemuran. Sistem ini menggunakan sensor untuk mendeteksi dua kondisi utama yang memerlukan penutupan jemuran: **Hujan** dan **Malam Hari**, sehingga pakaian Anda tetap kering secara otomatis.

> **Tujuan Utama:** Menjaga pakaian tetap kering tanpa intervensi manual, berdasarkan kondisi cuaca dan waktu.

---

## 🏗️ Komponen Utama

Sistem ini dibangun di atas mikrokontroler Arduino Uno dengan tiga komponen input dan satu aktuator output.

| Komponen | Pin Arduino | Fungsi | Keterangan |
| :--- | :--- | :--- | :--- |
| **Arduino Uno** | N/A | Otak pengontrol. | Platform utama. |
| **Servo Motor SG90** | **D9** (Signal) | **Aktuator** untuk menggerakkan engsel. | Mengatur posisi Buka/Tutup. |
| **Rain Sensor Module** | **D2** (DO) | Input Digital. | **Deteksi Hujan** (Output LOW = Basah). |
| **LDR (Light Dependent Resistor)** | **A0** (Analog) | Input Analog. | **Deteksi Siang/Malam** (Cahaya). |
| **Indikator LED** | D13 (Hijau) & D12 (Merah) | Visualisasi Status. | Hijau: Aman (Buka) | Merah: Tutup (Bahaya). |

---

## 🧠 Logika Kerja

Sistem ini beroperasi berdasarkan logika *IF-ELSE* sederhana untuk mengontrol aktuator (Servo):

| Kondisi | Status Cuaca & Waktu | Aksi Servo | Indikator |
| :---: | :---: | :---: | :---: |
| ✅ **Buka (Aman)** | Siang Hari **DAN** Tidak Hujan | Bergerak ke $0^\circ$ (POSISI\_BUKA) | 🟢 Hijau |
| ❌ **Tutup (Bahaya)** | Malam Hari **ATAU** Hujan | Bergerak ke $90^\circ$ (POSISI\_TUTUP) | 🔴 Merah |

## 🔗 Skema Rangkaian (Wiring Diagram)

* **Servo SG90:** Signal ke **D9**, VCC ke **5V**, GND ke **GND**.
* **Rain Sensor:** DO ke **D2**, VCC ke **5V**, GND ke **GND**.
* **LDR:** Dihubungkan sebagai pembagi tegangan, titik tengah ke **A0**.
* **LED:** LED Hijau ke **D13**, LED Merah ke **D12** (masing-masing melalui resistor $220 \Omega$ ke GND).

## 🚀 Instalasi dan Penggunaan

### 1. Prasyarat

Pastikan Anda memiliki [Arduino IDE](https://www.arduino.cc/en/software) terinstal.

### 2. Library

Proyek ini memerlukan **Library Servo**.

1.  Buka Arduino IDE.
2.  Buka **Sketch** > **Include Library** > **Manage Libraries**.
3.  Cari `Servo` dan pastikan library tersebut sudah terinstal (biasanya sudah *built-in*).

### 3. Kalibrasi Kritis

Sebelum *upload*, Anda **WAJIB** menyesuaikan nilai-nilai berikut di dalam file `jemuran_otomatis.ino` agar sesuai dengan lingkungan fisik Anda:

| Variabel | Deskripsi | Perlu Disesuaikan? |
| :--- | :--- | :---: |
| `AMBANG_BATAS_LDR` | Nilai analog yang membedakan **Siang** dan **Malam**. | **YA** |
| `POSISI_BUKA` | Sudut servo ($0^\circ$-$180^\circ$) saat jemuran **terbuka penuh**. | **YA** |
| `POSISI_TUTUP` | Sudut servo ($0^\circ$-$180^\circ$) saat jemuran **tertutup penuh**. | **YA** |

### 4. Upload Code

1.  Buka file `jemuran_otomatis.ino` di IDE.
2.  Pilih Board (`Arduino Uno`) dan Port yang benar.
3.  Klik **Upload**.
4.  Buka **Serial Monitor** (Baud Rate 9600) untuk memantau status sistem secara *real-time*.

## 👨‍💻 Kontribusi

Proyek ini terbuka untuk kontribusi! Jika Anda memiliki ide untuk peningkatan (misalnya, *delay* setelah hujan berhenti, atau fitur *manual override*), silakan buat *Pull Request*.

## 📄 Lisensi

Proyek ini dilisensikan di bawah Lisensi **MIT** - lihat file [LICENSE] untuk detail lebih lanjut.