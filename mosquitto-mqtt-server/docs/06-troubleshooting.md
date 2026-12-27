# 06 — Troubleshooting

## Service gagal aktif

```bash
sudo systemctl status mosquitto --no-pager
sudo journalctl -u mosquitto -n 100 --no-pager
```

Validasi sintaks konfigurasi:

```bash
sudo mosquitto -c /etc/mosquitto/mosquitto.conf -t
```

## Periksa listener

```bash
sudo ss -tlnp | grep -E ':(8883|1883)\b'
```

Repository ini mengharapkan listener TLS pada 8883.

## Periksa permission sertifikat

```bash
sudo ls -ld /etc/mosquitto/certs
sudo ls -l /etc/mosquitto/certs/
```

Direktori harus dapat dilalui dan file harus dapat dibaca oleh grup `mosquitto`.
Private key tidak boleh dapat dibaca oleh semua user.

## Periksa DNS dan firewall

```bash
getent hosts mqtt.example.com
sudo ufw status
```

Periksa juga firewall/security group dari penyedia VPS.

## Kesalahan umum

- `Unable to load server certificate`: file sertifikat tidak ada atau permission salah.
- `Address already in use`: port 8883 sudah dipakai proses lain.
- `Not authorized`: username/password salah atau ACL tidak memberi izin topik.
- TLS hostname mismatch: klien mengakses nama host yang tidak tercantum pada sertifikat.
- Connection timeout: DNS, firewall VPS, atau firewall provider belum benar.
