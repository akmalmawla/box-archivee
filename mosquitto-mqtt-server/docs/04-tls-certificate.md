# 04 — Sertifikat TLS dengan Let's Encrypt

Listener broker menggunakan TLS pada TCP 8883. Sertifikat harus cocok dengan nama domain
yang digunakan klien untuk terhubung.

## Prasyarat

1. DNS A record domain sudah mengarah ke IP publik VPS.
2. TCP port 80 dapat dijangkau dari internet saat Certbot standalone melakukan validasi.
3. Tidak ada layanan lain yang sedang memakai port 80 ketika Certbot berjalan.

## Terbitkan sertifikat

```bash
sudo apt update
sudo apt install -y certbot
sudo certbot certonly --standalone -d mqtt.example.com
```

Ganti `mqtt.example.com` dengan domain milikmu.

## Pasang sertifikat ke Mosquitto

Dari direktori repository:

```bash
sudo bash scripts/install-certificate.sh mqtt.example.com
```

Skrip menyalin `fullchain.pem` dan `privkey.pem` ke direktori yang dapat dibaca service
Mosquitto dengan permission terbatas.

## Renewal otomatis

Certbot umumnya memasang timer renewal. Karena sertifikat disalin ke direktori Mosquitto,
buat deploy hook agar sertifikat yang diperbarui disalin ulang dan broker direstart.

Ganti `mqtt.example.com` di perintah berikut dengan domain aktual:

```bash
sudo tee /etc/letsencrypt/renewal-hooks/deploy/reload-mosquitto.sh >/dev/null <<'EOF'
#!/usr/bin/env bash
set -euo pipefail
DOMAIN="mqtt.example.com"
LIVE_DIR="/etc/letsencrypt/live/${DOMAIN}"
install -d -o root -g mosquitto -m 0750 /etc/mosquitto/certs
install -o root -g mosquitto -m 0640 "${LIVE_DIR}/fullchain.pem" /etc/mosquitto/certs/server.crt
install -o root -g mosquitto -m 0640 "${LIVE_DIR}/privkey.pem" /etc/mosquitto/certs/server.key
systemctl restart mosquitto
EOF

sudo chmod 750 /etc/letsencrypt/renewal-hooks/deploy/reload-mosquitto.sh
```

Uji timer renewal:

```bash
sudo certbot renew --dry-run
```

Jika menggunakan metode standalone, port 80 harus dapat diakses saat proses renewal.
