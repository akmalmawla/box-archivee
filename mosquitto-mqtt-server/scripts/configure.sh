#!/usr/bin/env bash
set -euo pipefail

if [[ "${EUID}" -ne 0 ]]; then
  echo "Jalankan dengan: sudo bash scripts/configure.sh"
  exit 1
fi

REPO_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
install -d -o root -g mosquitto -m 0750 /etc/mosquitto/certs
install -d -o mosquitto -g mosquitto -m 0750 /var/log/mosquitto
install -d -o mosquitto -g mosquitto -m 0750 /var/lib/mosquitto

install -o root -g root -m 0644 \
  "$REPO_DIR/config/mosquitto.conf" \
  /etc/mosquitto/mosquitto.conf

install -o root -g mosquitto -m 0640 \
  "$REPO_DIR/config/aclfile" \
  /etc/mosquitto/aclfile

echo "Konfigurasi dan ACL telah dipasang."
echo "Belum menjalankan/restart broker: sertifikat TLS dan akun MQTT harus disiapkan dahulu."
