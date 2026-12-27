#!/usr/bin/env bash
set -euo pipefail

if [[ "${EUID}" -ne 0 ]]; then
  echo "Jalankan dengan: sudo bash scripts/install.sh"
  exit 1
fi

apt-get update
DEBIAN_FRONTEND=noninteractive apt-get install -y \
  mosquitto mosquitto-clients ca-certificates

systemctl enable mosquitto
echo "Paket Mosquitto terpasang. Lanjutkan dengan: sudo bash scripts/configure.sh"
