# Velthyra Arsenal

![Version](https://img.shields.io/badge/version-1.0.0-2ecc71?style=for-the-badge)
![Platform](https://img.shields.io/badge/platform-windows-0078d4?style=for-the-badge)
![GTA San Andreas](https://img.shields.io/badge/gta%20san%20andreas-us%201.0-4a9eff?style=for-the-badge)
![Type](https://img.shields.io/badge/type-asi%20plugin-f0a030?style=for-the-badge)
![CLEO](https://img.shields.io/badge/cleo-not%20required-7b61ff?style=for-the-badge)
[![License](https://img.shields.io/badge/license-mit%20%2B%20closed%20core-555555?style=for-the-badge)](#lisans)

[English](README.md) | **Türkçe**

Velthyra Arsenal, GTA San Andreas'ta CJ'nin bütün silahları birlikte taşımasını sağlayan bir ASI eklentisidir.

Oyunun orijinalinde her silah türü için tek yer vardır. AK-47 alınca M4 gider, Tec-9 alınca Micro Uzi gider. Bu eklentiyle silahlar artık birbirini silmez. Hepsi üstünde kalır ve her birinin mermisi ayrı tutulur.

> Doğrulanan sürüm GTA San Andreas 1.0 US. Başka bir sürümde eklenti hiçbir şeyi değiştirmez ve kapalı kalır.

## Özellikler

- **Hepsini taşı.** Aynı türden silahlar birlikte üstünde durur.
- **Aynı tuşlar.** Fare tekerleğiyle ya da her zamanki silah tuşlarıyla geçersin.
- **Ayrı mermi.** M4 ile AK-47 artık aynı mermiyi paylaşmaz.
- **Kendiliğinden geçiş.** Mermisi biten silahın yerine aynı türden sıradaki silah gelir.
- **Kolay toplama.** Yerdeki silahın üstünden geçince alırsın, elindeki silah değişmez.
- **Kayıtla birlikte saklanır.** Fazla silahlar kayıt dosyanın yanında tutulur ve kaydı açınca geri gelir.
- **Görevlere uyumlu tasarım.** Silahlarını alıp geri veren görevler, ara sahneler ve rampage bölümleri düşünülerek yazıldı.
- **Ek kurulum istemez.** CLEO gerekmez.

## Desteklenen silahlar

| Tür | Birlikte taşınan silahlar |
| --- | --- |
| Yakın dövüş | Golf sopası, cop, bıçak, beyzbol sopası, kürek, bilardo sopası, katana, motorlu testere |
| Tabanca | 9mm, susturuculu 9mm, Desert Eagle |
| Pompalı | Pompalı tüfek, kısa namlulu pompalı, Combat Shotgun |
| Hafif makineli | Micro Uzi, MP5, Tec-9 |
| Saldırı tüfeği | AK-47, M4 |
| Tüfek | Av tüfeği, keskin nişancı tüfeği |
| Ağır silah | Roketatar, güdümlü roketatar, alev makinesi, minigun |
| Atılanlar | El bombası, göz yaşartıcı gaz, molotof, uzaktan patlatılan bomba |
| Ekipman | Sprey boya, yangın söndürücü, fotoğraf makinesi |

Yumruk, muşta, hediyeler, gözlükler, paraşüt ve bomba kumandası oyunun orijinalindeki gibi çalışır.

## Gerekenler

- GTA San Andreas 1.0 US
- Bir ASI yükleyici

## Kurulum

1. Hazır dosyaların bulunduğu [`hazir`](hazir) klasörünü aç.
2. `VelthyraArsenal.asi` ve `VelthyraArsenal.ini` dosyalarını oyun klasörüne, `gta_sa.exe` dosyasının yanına kopyala.
3. Oyunu başlat.

Kaldırmak için bu iki dosyayı silmen yeterli.

## Ayarlar

`VelthyraArsenal.ini` dosyasını herhangi bir metin düzenleyiciyle aç.

| Ayar | Değer | Sonuç |
| --- | --- | --- |
| `OtomatikAl` | `1` | Yerdeki silahlar üstünden geçince alınır. Baştan bu değer seçilidir. |
| `OtomatikAl` | `0` | Oyunun eski hali. Aynı türden silahın varsa almak için TAB tuşuna basarsın. |

Değiştirdikten sonra oyunu yeniden başlat.

## Sorun giderme

Eklenti her açılışta oyun klasörüne `VelthyraArsenal.log` dosyasını yazar.

| Gördüğün | Anlamı |
| --- | --- |
| `Velthyra Arsenal etkin` yazısı | Eklenti çalışıyor. |
| `HATA` ile başlayan oyun sürümü satırı | Oyun sürümün desteklenmiyor ya da başka bir mod oyunun aynı yerini değiştirmiş. |
| Log dosyası yok | Eklenti yüklenmemiş. ASI yükleyicini ve dosyaların `gta_sa.exe` yanında olduğunu kontrol et. |

## Bilmen gerekenler

- Ölünce ya da yakalanınca silahlarını oyunun normal kuralına göre kaybedersin.
- Fazla silahlar kaydının yanında `.velthyra` ile biten küçük bir dosyada durur. Kaydını başka bilgisayara taşırsan bu dosyayı da taşı.
- Eklenti tek oyunculu oyun için yapıldı. SA-MP sunucularında kendini kapatacak şekilde yazıldı, ancak gerçek bir sunucuda denenmedi.

## Derleme

Windows ve C++ masaüstü araçları kurulu Visual Studio 2026 gerekir. `derle.bat` dosyasını çalıştır, sonuç `build` klasörüne çıkar.

```text
src/     silah mantığı, açık kaynak
lib/     engine.lib, oyunla bağlantı kuran derlenmiş kısım
hazir/   kullanıma hazır eklenti
```

Silah mantığının tamamı `src` klasöründedir. Oyunla bağlantı kuran kısım kapalı kaynaktır ve `lib/engine.lib` olarak derlenmiş halde gelir. Arayüzü [`src/engine.h`](src/engine.h) dosyasındadır.

## Lisans

- `src` klasörü ve projenin geri kalanı [MIT lisansı](LICENSE) altındadır.
- `lib/engine.lib` ve onun hazır eklentinin içindeki kodu MIT kapsamında değildir. Koşulları [`lib/LICENSE.txt`](lib/LICENSE.txt) dosyasındadır. Kısaca bu projeden türeyen ücretsiz projelerde değiştirmeden kullanıp paylaşabilirsin, kaynak koda geri çeviremez ve satamazsın.

Bu proje Rockstar Games ile bağlantılı değildir ve oyuna ait dosya içermez.
