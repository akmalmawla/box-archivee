# 01 — Prasyarat dan jaringan

## Yang dibutuhkan

- Ubuntu VPS yang dapat diakses melalui SSH.
- Hak akses `sudo`.
- IP publik VPS.
- Domain/subdomain, misalnya `mqtt.example.com`.
- Akses untuk mengubah DNS domain.
- Port TCP 80 untuk validasi Certbot HTTP-01 saat penerbitan/renewal standalone.
- Port TCP 8883 untuk MQTT over TLS.

## DNS

Buat DNS record:

| Type | Name | Value |
|---|---|---|
| A | mqtt | IP publik VPS |

Tunggu propagasi DNS. Dari komputer lokal, periksa:

```bash
nslookup mqtt.example.com
```

Alamat yang muncul harus sesuai dengan IP publik VPS.

## Firewall

Izinkan:
- TCP 22 (atau port SSH yang kamu gunakan).
- TCP 80 saat menggunakan Certbot standalone.
- TCP 8883 untuk koneksi MQTT TLS.

Contoh UFW:

```bash
sudo ufw allow OpenSSH
sudo ufw allow 80/tcp
sudo ufw allow 8883/tcp
sudo ufw status
```

Jika UFW belum aktif, pastikan aturan SSH benar sebelum menjalankan `sudo ufw enable`.
Selain UFW, periksa juga firewall/security group pada panel penyedia VPS.

Jangan membuka TCP 1883 ke internet untuk konfigurasi repository ini.
