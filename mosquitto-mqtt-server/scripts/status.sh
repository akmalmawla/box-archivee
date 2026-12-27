#!/usr/bin/env bash
set -euo pipefail

systemctl --no-pager --full status mosquitto || true
echo
echo "Listener TCP:"
ss -tlnp | grep -E ':(8883|1883)\b' || true
echo
echo "Log terbaru:"
journalctl -u mosquitto -n 40 --no-pager
