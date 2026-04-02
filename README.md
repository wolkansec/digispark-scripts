# Digispark Scripts
Bu repo, Digispark ATtiny85 tabanlı mini USB geliştirme kartı için çeşitli Arduino scriptlerini içerir. Bu küçük ama güçlü cihaz, bilgisayarlara takıldığında klavye veya fare gibi davranarak otomasyon görevleri gerçekleştirebilir [^3^][^7^].

## Ne Amaçla ve Nasıl Çalışır?
Digispark, Arduino IDE ile programlanabilen, USB portuna takılabilen ufak bir mikrodenetleyicidir. Özellikle HID (Human Interface Device) saldırı simülasyonları, otomasyon scriptleri ve güvenlik testleri için kullanılır [^1^][^7^].

## Scriptler
| Dosya | Açıklama |
|-------|----------|
| `keylogger.ino` | Tuş vuruşlarını kaydeden temel keylogger uygulaması |
| `Reverse_Shell.ino` | Uzak erişim için reverse shell bağlantısı kurar |
| `WiFi_Sifre.ino` | WiFi profillerini ve şifrelerini çıkarır |
| `hesap_olusturucu.ino` | Sistemde yeni kullanıcı hesabı oluşturur |
| `Duvar_Kagidi_Degistirici.ino` | Masaüstü duvar kağıdını değiştirir |

## Gereksinimler
- Arduino IDE
- Digistump AVR Boards paketi
- Digispark Sürücüleri (Windows için)

## Yasal Uyarı
> Bu scriptler yalnızca eğitim amaçlı ve yetkilendirilmiş sistemlerde kullanılmak üzere hazırlanmıştır. 
> - Kendi cihazlarınızda veya izin aldığınız sistemlerde test edin
> - Başkalarının cihazlarına izinsiz müdahale etmek yasa dışıdır
> - Kötüye kullanımdan doğacak sorumluluk tamamen kullanıcıya aittir
