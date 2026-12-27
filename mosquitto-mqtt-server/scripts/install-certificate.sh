#!/usr/bin/env bash
set -euo pipefail

if [[ "${EUID}" -ne 0 ]]; then
  echo "Jalankan dengan sudo."
  exit 1
fi

DOMAIN="${1:-}"
if [[ -z "$DOMAIN" ]]; then
  echo "Pemakaian: sudo bash scripts/install-certificate.sh mqtt.example.com"
  exit 1
fi

LIVE_DIR="/etc/letsencrypt/live/${DOMAIN}"
if [[ ! -r "${LIVE_DIR}/fullchain.pem" || ! -r "${LIVE_DIR}/privkey.pem" ]]; then
  echo "Sertifikat tidak ditemukan di ${LIVE_DIR}."
  echo "Terbitkan sertifikat terlebih dahulu. Lihat docs/04-tls-certificate.md."
  exit 1
fi

install -d -o root -g mosquitto -m 0750 /etc/mosquitto/certs
install -o root -g mosquitto -m 0640 \
  "${LIVE_DIR}/fullchain.pem" /etc/mosquitto/certs/server.crt
install -o root -g mosquitto -m 0640 \
  "${LIVE_DIR}/privkey.pem" /etc/mosquitto/certs/server.key

echo "Sertifikat disalin. Periksa domain pada sertifikat, lalu jalankan:"
echo "sudo systemctl restart mosquitto"
