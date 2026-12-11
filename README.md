# digispark-scripts

Digispark ATtiny85 (V-USB HID) için payload koleksiyonu. Her sketch tek başına
derlenir; hepsi **dosyaya yaz → base64 → dışarı gönder** (veya log'u ekrana yaz)
mantığıyla çalışır.

> Yalnızca yetkili olduğunuz cihazlarda, lab veya yazılı izin verilmiş
> engagement'larda kullanın.

## Donanım / kurulum

- Digispark ATtiny85 (Default – 16.5 MHz), Micronucleus bootloader
- Arduino IDE → Tercihler → Ek Board URL: `http://digistump.com/package_digistump_index.json`
- Boards Manager → "Digistump AVR Boards"
- Kütüphane: `DigiKeyboard` (core ile gelir)
- iOS için **Lightning → USB Camera Adapter** (MD821) veya USB-C → USB-A dişi adaptör gerekir

Yükleme: **Yükle** → "Plug in your device" → 60 sn içinde kartı tak (bazı
kartlarda iki kez takmak gerekir).

## Scriptler

| Script | Hedef | Yöntem | Exfil |
|---|---|---|---|
| `ios_pin_bruteforce` | iOS kilit ekranı | PIN listesi + Apple kilit süreleri | Spotlight→Safari ile `GET /u/<id>?d=<b64>` |
| `android_pin_tester` | Android kilit ekranı | PIN listesi + bekleme | Log + `d=<b64>` odaklı uygulamaya yazılır |
| `win_revshell_exfil` | Windows 10/11 | Win+R → cmd → PowerShell | `POST /u/<id>` + TCP reverse shell |
| `win_wifi_dump` | Windows 10/11 | `netsh wlan show profiles key=clear` | `POST /u/<id>` |
| `win_chrome_creds` | Windows + Chrome | `Login Data` kopyası | `POST /u/<id>` |
| `linux_revshell_exfil` | Linux masaüstü | Ctrl+Alt+T → bash | `curl POST` + `/dev/tcp` shell |
| `linux_enum_report` | Linux | Keşif (SUID, cron, port, sudo) | `curl POST` |

## Exfil sunucusu

```bash
python3 server/exfil_server.py --host 0.0.0.0 --port 8080 --shell-port 4444 --loot ./loot
```

- `POST /u/<id>` gövdesi base64 → çözülür, `loot/` altına yazılır, `loot/index.log`'a düşer
- `GET /u/<id>?d=<b64>` URL-safe base64 kabul eder (iOS beacon'ı bunu kullanır)
- Reverse shell: `nc` yerine pty köprüsü, `bash -i` etkileşimli çalışır

Çözümleme örneği:

```bash
base64 -d loot/wifi01_post_20260101-101500.bin
```

## Her sketch'te değiştirilecekler

1. `HOST` / `PORT` — kendi dinleyici adresin
2. `ID` — vaka kimliği (loot dosya adına düşer)
3. `KEY_DELAY_MS` — kayıp karakter varsa artır (10 → 20)
4. `STARTUP_WAIT_MS` — yavaş makinelerde artır
5. PIN listeleri cihazın gerçek uzunluğunda olmalı (4/6 hane)

## Kısıtlar ve notlar

- **Flash ~6 KB.** Uzun PowerShell komutları için metinler `PROGMEM`'de tutulur.
  Daha uzun payload gerekirse komutu kısalt veya parçalara böl.
- **USB debug yok.** `DigiKeyboard.delay()` kullanın; düz `delay()` host'un
  klavyeyi düşürmesine yol açar.
- **Windows:** `-w h` (pencere gizli) + `-ep b` (bypass). Defender/AMSI açıksa
  yakalanabilir; bu repodaki payload'lar EDR testi için tasarlandı, gizleme
  iddiası yoktur.
- **Chrome:** v80+ kayıtlar AES-GCM; dosya toplanır, çözme çevrimdışı yapılır.
- **iOS:** 10 hatalı denemede "Erase Data" açıksa cihaz silinir; cihaz
  kilitlenirse Beacon çalışmaz.
- **Android:** log uygulamaya yazılır; otomatik HTTP beacon güvenilir değildir.

## Klasör yapısı

```
scripts/<sketch_adi>/<sketch_adi>.ino   # Arduino IDE şartı: klasör adı = .ino adı
server/exfil_server.py
```

## Lisans

MIT — `LICENSE` dosyası ekleyin.
