# Velthyra Arsenal

GTA San Andreas için çoklu silah eklentisi. Aynı türden silahlar artık birbirini silmez, CJ hepsini birlikte taşır. M4 ile AK-47, Tec-9 ile Micro Uzi ve MP5 aynı anda üstünde durur.

## Özellikler

- Silahlar arasında her zamanki tuşlarla ve fare tekerleğiyle geçilir
- Her silahın mermisi ayrı tutulur
- Mermisi biten silahın yerine aynı türden sıradaki silah gelir
- Yerdeki silahlar üstünden geçince alınır, eldeki silah değişmez
- Fazla silahlar oyun kaydıyla birlikte saklanır
- Ölünce ya da yakalanınca oyunun normal kuralı geçerlidir

## Gerekenler

- GTA San Andreas 1.0 US
- Bir ASI yükleyici

Farklı bir oyun sürümünde eklenti hiçbir şeyi değiştirmeden kapalı kalır ve bunu `VelthyraArsenal.log` dosyasına yazar.

## Kurulum

1. `hazir` klasöründeki `VelthyraArsenal.asi` ve `VelthyraArsenal.ini` dosyalarını oyun klasörüne kopyala
2. Oyunu aç

Kaldırmak için bu iki dosyayı silmen yeterli.

## Ayar

`VelthyraArsenal.ini` içindeki `OtomatikAl` değeri 1 ise yerdeki silahlar kendiliğinden alınır. 0 yaparsan oyunun eski TAB tuşlu haline döner.

## Derleme

Visual Studio 2026 ve C++ masaüstü araçları gerekir. `derle.bat` dosyasını çalıştır, sonuç `build` klasörüne çıkar.

## Kaynak kod hakkında

Silah mantığının tamamı `src` klasöründe açıktır. Oyunla bağlantı kuran bölüm kapalı kaynaktır ve `lib/engine.lib` içinde derlenmiş olarak gelir. Bu bölümün arayüzü `src/engine.h` dosyasındadır.

## Notlar

- Eklenti tek oyunculu mod içindir, SA-MP sunucularında kendini kapatacak şekilde yazılmıştır
- Resmi bir Rockstar Games ürünü değildir ve oyuna ait dosya içermez

## Lisans

- `src` klasörü ve projenin geri kalanı MIT lisansıyla herkese serbesttir, ayrıntılar `LICENSE` dosyasında
- `lib/engine.lib` ve onun hazır eklentinin içindeki kodu MIT kapsamında değildir, koşulları `lib/LICENSE.txt` dosyasında
