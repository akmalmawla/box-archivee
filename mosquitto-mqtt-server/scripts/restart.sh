#!/usr/bin/env bash
set -euo pipefail

if [[ "${EUID}" -ne 0 ]]; then
  echo "Jalankan dengan: sudo bash scripts/restart.sh"
  exit 1
fi

mosquitto -c /etc/mosquitto/mosquitto.conf -t
systemctl enable mosquitto
systemctl restart mosquitto
systemctl --no-pager --full status mosquitto
