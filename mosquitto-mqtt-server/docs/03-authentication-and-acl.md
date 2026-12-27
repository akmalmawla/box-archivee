# 03 — Autentikasi dan ACL

## Autentikasi

Konfigurasi menolak koneksi anonim:

```conf
allow_anonymous false
password_file /etc/mosquitto/passwd
```

Buat/perbarui akun melalui:

```bash
sudo bash scripts/setup-users.sh
```

Jangan mengunggah `/etc/mosquitto/passwd` ke GitHub. File tersebut berisi hash password
dan harus tetap berada di server.

## Hak akses topik

| User | Hak | Topic |
|---|---|---|
| worker | write | `esp32/ESP32_001/command` |
| worker | read | `esp32/ESP32_001/status` |
| worker | read | `esp32/ESP32_001/ack` |
| esp32 | read | `esp32/ESP32_001/command` |
| esp32 | write | `esp32/ESP32_001/status` |
| esp32 | write | `esp32/ESP32_001/ack` |

ACL berada di `config/aclfile` dan dipasang ke `/etc/mosquitto/aclfile`.

Jika ID perangkat berubah, ubah ACL di repository, salin ulang file tersebut, lalu validasi
dan restart broker:

```bash
sudo install -o root -g mosquitto -m 0640 config/aclfile /etc/mosquitto/aclfile
sudo bash scripts/restart.sh
```
