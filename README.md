# Kampüs Kütüphanesi ve Öğrenci Hizmetleri Otomasyonu

**Ders:** BLP 205 Veri Yapıları – Final Projesi
**Grup:** 14 (BLP205-2026-GUZ-FINAL-PROJESI-GRUP-14)
**Kurum:** Doğuş Üniversitesi MYO – Bilgisayar Programcılığı
**Dil / Standart:** C++11 (konsol uygulaması)

## Projenin Amacı

Bir kampüs kütüphanesinin temel işlerini (kitap kataloğu, duyurular, ödünç bekleme sırası, işlem geçmişi, kitap sıralama/arama ve kampüs içi rota bulma) konsol üzerinden yöneten bir otomasyon geliştirmek. Projede her iş, derste işlenen bir veri yapısı veya algoritma ile **STL konteyneri kullanmadan** kendimiz tarafından gerçekleştirilmiştir.

## Ekip

Görev dağılımı ve kişi bazlı katkılar için: [GOREV_DAGILIMI.md](GOREV_DAGILIMI.md)

## Kullanılan Veri Yapıları ve Algoritmalar

| Modül | Konu | Veri yapısı / Algoritma | Dosya |
|---|---|---|---|
| 1A | Kitap kataloğu | Çift yönlü bağlı liste (`prev` / `next`) | `modul1_kitap.*` |
| 1B | Duyuru panosu | Tek yönlü dairesel bağlı liste | `modul1_duyuru_dosya.*` |
| 1B | Kalıcı kayıt | Dosyaya yazma / okuma (`ofstream` / `ifstream`) | `modul1_duyuru_dosya.*` |
| 2 | İşlem geçmişi | Bağlı liste tabanlı yığın (LIFO) | `modul2_yigin_kuyruk.*` |
| 2 | Ödünç bekleme sırası | Bağlı liste tabanlı kuyruk (FIFO) | `modul2_yigin_kuyruk.*` |
| 3 | Kitap sıralama | Bubble Sort, Insertion Sort, Quick Sort | `modul3_siralama.*` |
| 3 | Kitap arama | Binary Search (ikili arama) | `modul3_siralama.*` |
| 4 | Kampüs rotası | Komşuluk matrisi, BFS, DFS, Dijkstra | `modul4_graf.*` |

## Dosya Yapısı

```
main.cpp                    Ana menü, örnek veriler, çıkışta bellek temizliği
ortak.h / ortak.cpp         Güvenli girdi okuma ve ortak yardımcı fonksiyonlar
modul1_kitap.*              Modül 1A – Kitap kataloğu
modul1_duyuru_dosya.*       Modül 1B – Duyuru panosu ve dosya işlemleri
modul2_yigin_kuyruk.*       Modül 2  – Yığın ve kuyruk
modul3_siralama.*           Modül 3  – Sıralama ve arama
modul4_graf.*               Modül 4  – Graf ve kampüs rotası
TEST_SENARYOLARI.md         Test tablosu
GOREV_DAGILIMI.md           Ekip görev dağılımı
ekran_goruntuleri/          Program ekran görüntüleri
```

## Derleme ve Çalıştırma

```bash
g++ -std=c++11 *.cpp -o kutuphane
./kutuphane
```

Uyarıları da görmek için:

```bash
g++ -std=c++11 -Wall -Wextra *.cpp -o kutuphane
```

## Menü Özeti

```
1. Modül 1 - Kitap Kataloğu, Duyurular, Dosya (Bağlı Listeler)
   1. Başa Kitap Ekle
   2. Sona Kitap Ekle
   3. Belirli Bir ID'den Önce Kitap Ekle
   4. ID ile Kitap Sil
   5. Kitapları Listele (Baştan Sona - next)
   6. Kitapları Listele (Sondan Başa - prev)
   7. Katalog Analizi
   8. Duyuru Panosu (Dairesel Bağlı Liste)
   9. Dosya İşlemleri (Kataloğu Yaz / Oku)
2. Modül 2 - Ödünç Sırası ve İşlem Geçmişi (Kuyruk / Yığın)
3. Modül 3 - Kitap Sıralama ve Arama Algoritmaları
4. Modül 4 - Kampüs Rota Analizi (Graf)
0. Çıkış
```

## Örnek Kullanım

Program açılışında örnek veriler (7 kitap, 4 duyuru, ödünç sırasında 3 öğrenci, 6 birimlik kampüs grafı) otomatik yüklenir. Kullanıcı ana menüden bir modül, ardından ilgili alt işlemi seçer.

**Ana menü:**

```
============================================================
  KAMPUS KUTUPHANESI VE OGRENCI HIZMETLERI OTOMASYONU
============================================================
  1. Modul 1 - Kitap Katalogu, Duyurular, Dosya (Bagli Listeler)
  2. Modul 2 - Odunc Sirasi ve Islem Gecmisi (Kuyruk / Yigin)
  3. Modul 3 - Kitap Siralama ve Arama Algoritmalari
  4. Modul 4 - Kampus Rota Analizi (Graf)
  0. Cikis
------------------------------------------------------------
Seciminiz:
```

**Örnek 1 – Kitapları listeleme (Modül 1A):** `1` → `5`

```
ID      Kitap Adi                       Yazar                      Sayfa
------------------------------------------------------------------------
104     Algoritmalara Giris             Thomas H. Cormen            1312
101     Veri Yapilari ve Algoritmalar   Rifat Colkesen               420
...
Toplam kitap: 7
```

**Örnek 2 – En kısa rota / Dijkstra (Modül 4):** `4` → `4` → başlangıç `0` → hedef `5`

```
============================================================
  EN KISA ROTA (DIJKSTRA)
============================================================
Toplam mesafe: 290 metre
Rota: Merkez Kutuphane -> Yemekhane ve Sosyal Alan -> Konferans Salonu
```

**Örnek 3 – Hatalı giriş kontrolü:** Ana menüde harf (`abc`) veya aralık dışı sayı girilirse program uyarı verip girişi yeniden ister; hiçbir modül çökmeden çalışmaya devam eder. Çıkışta (`0`) tüm modüllerin bağlı liste / yığın / kuyruk düğümleri `delete` ile serbest bırakılır ve silinen düğüm sayıları ekrana yazılır.

## Kampüs Modeli

Modül 4, kampüsü **yönsüz ve ağırlıklı bir graf** olarak modeller. Her kampüs birimi grafın bir düğümü, birimler arasındaki yürünebilir yollar ise kenarlarıdır. Kenar ağırlıkları metre cinsinden yürüme mesafesidir. Graf, `6 × 6` boyutunda bir **komşuluk matrisi** (`int komsulukMatrisi[6][6]`) ile tutulur; `0` değeri iki birim arasında doğrudan yol olmadığını gösterir. Matris simetriktir (`[a][b] == [b][a]`).

### Birimler (düğümler)

| No | Birim | Kısaltma |
|---|---|---|
| 0 | Merkez Kütüphane | MK |
| 1 | MYO Bilgisayar Laboratuvarı | BL |
| 2 | Mühendislik Binası | MB |
| 3 | Öğrenci İşleri | OI |
| 4 | Yemekhane ve Sosyal Alan | YS |
| 5 | Konferans Salonu | KS |

### Yollar (kenarlar) ve mesafeler

| Birim A | Birim B | Mesafe (m) |
|---|---|---|
| Merkez Kütüphane (0) | MYO Bilgisayar Lab. (1) | 120 |
| Merkez Kütüphane (0) | Mühendislik Binası (2) | 200 |
| Merkez Kütüphane (0) | Yemekhane (4) | 150 |
| MYO Bilgisayar Lab. (1) | Mühendislik Binası (2) | 90 |
| MYO Bilgisayar Lab. (1) | Öğrenci İşleri (3) | 160 |
| Mühendislik Binası (2) | Konferans Salonu (5) | 110 |
| Öğrenci İşleri (3) | Yemekhane (4) | 130 |
| Öğrenci İşleri (3) | Konferans Salonu (5) | 170 |
| Yemekhane (4) | Konferans Salonu (5) | 140 |

Her birimin en az iki komşusu vardır ve graf bağlantılıdır (her birimden her birime bir yol bulunur). Bu model üzerinde Modül 4; komşuluk matrisini görüntüleme, **BFS** (genişlik öncelikli) ve **DFS** (derinlik öncelikli) gezinme ile iki birim arası **Dijkstra** en kısa rotasını sunar. Örneğin Merkez Kütüphane (0) → Konferans Salonu (5) en kısa rotası `Merkez Kütüphane → Yemekhane → Konferans Salonu` ve toplam **290 metredir**.

## Bilinen Sınırlılıklar

- Program yalnızca konsolda çalışır; Türkçe karakter sorunu yaşanmaması için kod ve ekran mesajları ASCII karakterlerle yazılmıştır.
- Veriler program kapanınca silinir; kalıcı kayıt yalnızca Modül 1B'deki dosya işlemleriyle yapılır.
- Kitap adı, yazar gibi metin alanlarında `|` karakteri kullanılamaz (dosya ayırıcısı olduğu için).

## Testler

Test senaryoları ve sonuçları: [TEST_SENARYOLARI.md](TEST_SENARYOLARI.md)

## Ekran Görüntüleri

Programın çalışan hâlinden alınan ekran görüntüleri [`ekran_goruntuleri/`](ekran_goruntuleri/) klasöründedir:

| Dosya | İçerik |
|---|---|
| `01_ana_menu.png` | Açılış ve ana menü |
| `02_modul1_katalog.png` | Modül 1 – Kitap kataloğu menüsü |
| `03_modul2_kuyruk_yigin.png` | Modül 2 – Ödünç kuyruğu (dequeue) ve işlem geçmişi yığını |
| `04_modul3_siralama_arama.png` | Modül 3 – Quick Sort ve Binary Search (ID 105 bulundu) |
| `05_modul4_dijkstra.png` | Modül 4 – Dijkstra ile en kısa rota |
