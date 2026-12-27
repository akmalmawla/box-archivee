# Mosquitto MQTT Broker — Ubuntu VPS

Repository deployment untuk **Eclipse Mosquitto MQTT Broker** pada Ubuntu VPS.
Cakupan repository ini hanya broker Mosquitto: instalasi, konfigurasi, autentikasi,
ACL, TLS, pengujian, logging, dan pemeliharaan.

## Struktur

```text
mosquitto-mqtt-server/
├── README.md
├── .gitignore
├── config/
│   ├── mosquitto.conf
│   └── aclfile
├── scripts/
│   ├── install.sh
│   ├── configure.sh
│   ├── setup-users.sh
│   ├── install-certificate.sh
│   ├── restart.sh
│   └── status.sh
└── docs/
    ├── 01-prerequisites-and-network.md
    ├── 02-installation.md
    ├── 03-authentication-and-acl.md
    ├── 04-tls-certificate.md
    ├── 05-testing.md
    ├── 06-troubleshooting.md
    └── 07-maintenance.md
```

## Konfigurasi topik bawaan

| Identitas MQTT | Izin | Topik |
|---|---|---|
| `worker` | Publish | `esp32/ESP32_001/command` |
| `worker` | Subscribe | `esp32/ESP32_001/status` dan `esp32/ESP32_001/ack` |
| `esp32` | Subscribe | `esp32/ESP32_001/command` |
| `esp32` | Publish | `esp32/ESP32_001/status` dan `esp32/ESP32_001/ack` |

Sesuaikan `ESP32_001` dan ACL jika ID perangkat berubah.

## Alur deployment singkat

1. Siapkan Ubuntu VPS dan domain/subdomain yang diarahkan ke IP publik VPS.
2. Upload repository ini ke GitHub.
3. SSH ke VPS, lalu clone repository.
4. Jalankan `scripts/install.sh`.
5. Jalankan `scripts/configure.sh`.
6. Buat akun dengan `scripts/setup-users.sh`.
7. Terbitkan sertifikat TLS sesuai `docs/04-tls-certificate.md`.
8. Pasang sertifikat dengan `scripts/install-certificate.sh DOMAIN`.
9. Buka TCP 8883 pada firewall VPS dan firewall provider.
10. Restart dan periksa Mosquitto.
11. Uji publish/subscribe mengikuti `docs/05-testing.md`.

## Mulai dari VPS

```bash
sudo apt update
sudo apt install -y git
git clone https://github.com/USERNAME/mosquitto-mqtt-server.git
cd mosquitto-mqtt-server

chmod +x scripts/*.sh
sudo bash scripts/install.sh
sudo bash scripts/configure.sh
sudo bash scripts/setup-users.sh
```

**Jangan lanjutkan ke restart final sebelum sertifikat TLS tersedia.**
Konfigurasi broker menggunakan listener TLS port `8883` dan menolak koneksi anonim.

## Keamanan penting

- Jangan commit password, file `passwd`, private key, atau file `.env`.
- Jangan menaruh password asli di dokumentasi atau perintah yang akan di-commit.
- Gunakan domain yang benar-benar mengarah ke VPS untuk sertifikat TLS.
- Jangan membuka port `1883` ke internet. Repository ini hanya mengaktifkan TLS pada `8883`.
- Jangan menjalankan `ufw enable` sebelum memastikan aturan SSH sudah diizinkan.
- `setup-users.sh` meminta password secara interaktif; password tidak ditulis ke repository.

## Perintah operasional

```bash
sudo systemctl status mosquitto
sudo systemctl restart mosquitto
sudo journalctl -u mosquitto -n 100 --no-pager
sudo journalctl -u mosquitto -f
```

Lisensi: MIT (silakan tambahkan file LICENSE jika ingin menerbitkannya dengan lisensi MIT).
