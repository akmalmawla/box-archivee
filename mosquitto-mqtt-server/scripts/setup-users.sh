#!/usr/bin/env bash
set -euo pipefail

if [[ "${EUID}" -ne 0 ]]; then
  echo "Jalankan dengan: sudo bash scripts/setup-users.sh"
  exit 1
fi

PASSWD_FILE="/etc/mosquitto/passwd"

if [[ ! -f "$PASSWD_FILE" ]]; then
  mosquitto_passwd -c "$PASSWD_FILE" worker
else
  mosquitto_passwd "$PASSWD_FILE" worker
fi

mosquitto_passwd "$PASSWD_FILE" esp32

chown root:mosquitto "$PASSWD_FILE"
chmod 0640 "$PASSWD_FILE"

echo "Akun worker dan esp32 telah dibuat/diperbarui."
