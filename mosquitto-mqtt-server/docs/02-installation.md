# 02 — Instalasi dan konfigurasi awal

## 1. SSH ke VPS

```bash
ssh USERNAME@IP_VPS
```

## 2. Clone repository

```bash
sudo apt update
sudo apt install -y git
git clone https://github.com/USERNAME/mosquitto-mqtt-server.git
cd mosquitto-mqtt-server
```

## 3. Instal paket

```bash
sudo bash scripts/install.sh
```

## 4. Pasang konfigurasi dan ACL

```bash
sudo bash scripts/configure.sh
```

Skrip ini memasang konfigurasi, tetapi sengaja tidak me-restart broker karena sertifikat TLS
dan akun belum tentu tersedia.

## 5. Buat akun

```bash
sudo bash scripts/setup-users.sh
```

Masukkan password saat diminta untuk akun `worker` dan `esp32`.
Gunakan password berbeda dan simpan di password manager.

## 6. Terbitkan dan pasang sertifikat

Ikuti `04-tls-certificate.md`.

## 7. Validasi dan restart

```bash
sudo bash scripts/restart.sh
```

Jika konfigurasi valid dan sertifikat dapat dibaca, service seharusnya aktif.

## 8. Periksa status

```bash
sudo bash scripts/status.sh
```
