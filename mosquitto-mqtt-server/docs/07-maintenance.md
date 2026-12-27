# 07 — Pemeliharaan broker

## Status dan log

```bash
sudo systemctl status mosquitto
sudo journalctl -u mosquitto -f
sudo tail -f /var/log/mosquitto/mosquitto.log
```

## Restart setelah perubahan konfigurasi

```bash
sudo mosquitto -c /etc/mosquitto/mosquitto.conf -t
sudo systemctl restart mosquitto
```

## Backup konfigurasi dan data

Simpan backup dengan aman, jangan commit backup yang berisi kredensial ke GitHub.

```bash
sudo tar -czf "$HOME/mosquitto-backup-$(date +%F).tar.gz" \
  /etc/mosquitto/mosquitto.conf \
  /etc/mosquitto/aclfile \
  /etc/mosquitto/passwd \
  /var/lib/mosquitto
```

File backup mengandung data sensitif; batasi aksesnya dan simpan di lokasi aman.

## Update paket

```bash
sudo apt update
sudo apt upgrade mosquitto mosquitto-clients
```

Setelah update, periksa:

```bash
sudo systemctl status mosquitto
sudo journalctl -u mosquitto -n 50 --no-pager
```
