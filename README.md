# Isıl Deney Simülasyonu

BTÜ Bilgisayar Mühendisliği, Algoritmalar ve Programlama proje ödevi (2026-2027 Güz).

- **Ad Soyad:** Enes Tuna
- **Öğrenci No:** 26360859423
- **Çalışma şekli:** Bireysel

Bir malzeme mühendisinin sekiz malzeme üzerinde yaptığı ısıl deneyleri taklit eden, C ile yazılmış konsol programı. Deney seçiliyor, değerler giriliyor, sonuçlar sekiz malzeme için "deney tutanağı" olarak yazdırılıyor. En yüksek ve en düşük sonucu veren malzeme ile kısa bir yorum da ekleniyor.

## Derleme ve çalıştırma
Gereken: C11 destekleyen bir derleyici (GCC ile denendi).

```bash
git clone https://github.com/enestna/AVP_26360859423_EnesTuna.git
cd AVP_26360859423_EnesTuna
gcc -std=c11 -Wall -Wextra src/deney_simulasyonu.c -o deney -lm
./deney
```

Windows'ta program konsolu kendisi UTF-8'e alıyor, Türkçe karakterler düzgün görünüyor.

## Deneyler
| No | Deney | Formül | Sonuç |
|---|---|---|---|
| 1 | Isı miktarı | Q = m·c·ΔT | J |
| 2 | Sıcaklık değişimi | ΔT = Q / (m·c) | °C |
| 3 | Kütle ölçümü | m = ρ·V | kg |
| 4 | Isı sığası | C = ρ·V·c | J/K |
| 5 | Boyca uzama | ΔL = L₀·α·ΔT | mm (son boy m) |
| 6 | Hacimce genleşme | ΔV = V₀·3α·ΔT | cm³ |
| 7 | Isı iletimi | P = k·A·(T₁ − T₂) / d | W |
| 8 | Isıtıcı süresi | t = m·c·ΔT / P | s, dk:sn |
| 9 | Isıl denge | T_son = (m₁·c·T₁ + m₂·c_su·T₂) / (m₁·c + m₂·c_su) | °C |

Malzemeler: Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam.

## Örnek çıktı
```
========== DENEY TUTANAĞI ==========
Mühendis : Enes Tuna
Sicil No : 26360859423
Deney 1  : Isı Miktarı
Girdiler : m = 1.00 kg, ΔT = 10.00 °C
------------------------------------
Alüminyum : Q =    9000.00 J
Bakır     : Q =    3850.00 J
Demir     : Q =    4500.00 J
Gümüş     : Q =    2350.00 J
Altın     : Q =    1290.00 J
Kurşun    : Q =    1280.00 J
Titanyum  : Q =    5230.00 J
Cam       : Q =    8400.00 J
------------------------------------
En yüksek : Alüminyum (9000.00 J)
En düşük  : Kurşun (1280.00 J)
Yorum     : Cisim ısı aldı.
            Özgül ısı büyüdükçe Q artar.
```

## Kodda neler var
- `struct` yok, malzeme bilgileri aynı indisli paralel dizilerde.
- Dizilere sadece pointer aritmetiğiyle erişiliyor: `*(c + i)`.
- Her deney ayrı fonksiyon. Sonuç dizisi `malloc` ile ayrılıyor, `free` ile geri veriliyor.
- Negatif kütle, uzunluk, alan, hacim, kalınlık ve güç ternary (`?:`) ile mutlak değere çevriliyor.
- Sıfıra bölme, menü dışı seçim ve sayı olmayan girişlerde uyarı verilip değer yeniden isteniyor.

## Dosyalar
- `src/deney_simulasyonu.c`: programın kodu
- `26360859423_EnesTuna.pdf`: proje raporu (kaynakça ve kullanılan araçlar raporda)
