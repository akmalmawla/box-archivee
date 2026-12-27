# 05 — Pengujian MQTT TLS

Ganti `mqtt.example.com` dengan domain broker yang tercantum pada sertifikat.
Jalankan pengujian dari komputer lain atau VPS menggunakan domain tersebut, bukan `localhost`,
agar pemeriksaan nama domain pada sertifikat tetap benar.

## 1. Terminal A — subscribe status

```bash
mosquitto_sub \
  -h mqtt.example.com -p 8883 \
  -u worker \
  -t 'esp32/ESP32_001/status' \
  --cafile /etc/ssl/certs/ca-certificates.crt \
  -v
```

Klien akan meminta password secara interaktif jika opsi `-P` tidak diberikan.

## 2. Terminal B — publish status

```bash
mosquitto_pub \
  -h mqtt.example.com -p 8883 \
  -u esp32 \
  -t 'esp32/ESP32_001/status' \
  --cafile /etc/ssl/certs/ca-certificates.crt \
  -m 'online'
```

Masukkan password `esp32` saat diminta. Terminal A seharusnya menerima pesan status.

## 3. Uji jalur command

Di Terminal A, subscribe sebagai akun `esp32`:

```bash
mosquitto_sub \
  -h mqtt.example.com -p 8883 \
  -u esp32 \
  -t 'esp32/ESP32_001/command' \
  --cafile /etc/ssl/certs/ca-certificates.crt \
  -v
```

Di Terminal B, publish sebagai akun `worker`:

```bash
mosquitto_pub \
  -h mqtt.example.com -p 8883 \
  -u worker \
  -t 'esp32/ESP32_001/command' \
  --cafile /etc/ssl/certs/ca-certificates.crt \
  -m 'test'
```

## Catatan password

Jika opsi `-P PASSWORD` digunakan, password dapat terlihat pada daftar proses atau shell history.
Karena itu contoh di atas membiarkan klien meminta password secara interaktif.

Pada Windows, gunakan CA bundle tepercaya yang sesuai atau jalankan pengujian dari Ubuntu.
Jangan menonaktifkan verifikasi sertifikat untuk pengujian produksi.
