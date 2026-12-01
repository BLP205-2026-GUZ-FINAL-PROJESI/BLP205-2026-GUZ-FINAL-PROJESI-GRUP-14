# Görev Dağılımı

**Proje:** Kampüs Kütüphanesi ve Öğrenci Hizmetleri Otomasyonu
**Ders:** BLP 205 Veri Yapıları
**Grup No:** 14

## Özet Tablo

| Öğrenci | Ad Soyad | Sorumlu Olduğu Bölüm | Dosyalar |
|---|---|---|---|
| 1. Öğrenci | Hasan Hüseyin İkiz | Proje iskeleti, ana menü, Modül 1A (çift yönlü bağlı liste), entegrasyon | `main.cpp`, `ortak.*`, `modul1_kitap.*`, `README.md` |
| 2. Öğrenci | Uygar Yıldız | Modül 1B (dairesel bağlı liste, dosya işlemleri), test tablosu | `modul1_duyuru_dosya.*`, `TEST_SENARYOLARI.md` |
| 3. Öğrenci | Yakup Güneş | Modül 2 (yığın ve kuyruk) | `modul2_yigin_kuyruk.*` |
| 4. Öğrenci | Yusuf Altan | Modül 3 (sıralama ve arama) | `modul3_siralama.*` |
| 5. Öğrenci | Hasan Hüseyin İkiz | Modül 4 (graf, BFS, DFS, Dijkstra) | `modul4_graf.*` |

> Not: Ekip 4 kişidir; 5 modül olduğu için proje iskeletini ve Modül 1A'yı yazan Hasan Hüseyin İkiz, Modül 4'ü (graf) de üstlenmiştir.

---

## 1. Öğrenci

- **Öğrenci No:** 202507012019
- **GitHub kullanıcı adı:** hhuseyinikiz27-collab
- **Yazdığı dosyalar:** `main.cpp`, `ortak.h`, `ortak.cpp`, `modul1_kitap.h`, `modul1_kitap.cpp`, `README.md`
- **Fonksiyonlar:** Ortak: `tamSayiOku` (iki aşırı yükleme), `metinOku`, `cizgiCiz`, `baslikYazdir`, `girdiAkisiBitti`, `tumBellegiTemizle`. Modül 1A: `basaEkle`, `sonaEkle`, `hedefOncesineEkle`, `idIleBul`, `idIleSil`, `ileriListele`, `geriListele`, `katalogAnalizi`, `kitapTabloBasligiYazdir`, `kitapYazdir`, `katalogBasi`, `katalogBoyutu`, `modul1Menu`.
- **Test ettiği bölümler:** Proje `-Wall -Wextra` ile uyarısız derlendi. Modül 1A menü işlemleri (ekleme/silme/listeleme/analiz), sınır durumları (boş katalog, olmayan/aynı ID, `|` karakteri, geçersiz sayfa) ve çıkışta tüm modüllerin bellek temizliği doğrulandı. Modül 4 testleri (4-1..4-6) tarafımca çalıştırıldı.
- **Ortak çalışmalar:** Proje iskeleti ve ana menü; tüm modüllerin ortak girdi (`tamSayiOku`/`metinOku`) ve ekran düzeni altyapısı; entegrasyon ve son teslim.

## 2. Öğrenci

- **Öğrenci No:** 202507012050
- **GitHub kullanıcı adı:** persilex
- **Yazdığı dosyalar:** `modul1_duyuru_dosya.h`, `modul1_duyuru_dosya.cpp`, `TEST_SENARYOLARI.md`
- **Fonksiyonlar:** `sonaDuyuruEkle`, `duyurulariListele`, `duyuruOrnekVeriYukle`, `duyuruMenu`, `duyurulariTemizle`, `kataloguDosyayaYaz`, `pozitifTamSayiOku`, `kitapSatiriniAyir`, `kataloguDosyadanOkuVeGoster`, `dosyaIslemleriMenu`
- **Test ettiği bölümler:** Modül 1B – duyuru panosu (dairesel liste, bir tam tur) ve dosya işlemleri (yaz/oku/bozuk satır/dosya yok).
- **Ortak çalışmalar:** Test senaryoları tablosunun kurulması.

## 3. Öğrenci

- **Öğrenci No:** 202507012044
- **GitHub kullanıcı adı:** YakupGns
- **Yazdığı dosyalar:** `modul2_yigin_kuyruk.h`, `modul2_yigin_kuyruk.cpp`
- **Fonksiyonlar:** `yiginPush`, `yiginPop`, `yiginPeek`, `yiginListele`, `yiginTemizle`, `kuyruktaOgrenciVar`, `kuyrugaEkle`, `kuyruktanCikar`, `kuyruguListele`, `kuyrukTemizle`, `menuKuyrugaEkle`, `islemKaydet`, `modul2OrnekVeriYukle`, `modul2Menu`, `modul2Temizle`
- **Test ettiği bölümler:** Modül 2 – yığın (push/pop/peek, boş yığın) ve kuyruk (enqueue/dequeue, boş kuyruk, aynı/negatif no), işlem geçmişi.
- **Ortak çalışmalar:** _

## 4. Öğrenci

- **Öğrenci No:** 202507012022
- **GitHub kullanıcı adı:** yusufalltan
- **Yazdığı dosyalar:** `modul3_siralama.cpp`
- **Fonksiyonlar:** `kitaplariDiziyeAktar`, `kitapTakasEt`, `bubbleSortSayfa`, `insertionSortSayfa`, `diziYazdir`, `sayfaSiralamalariniKarsilastir`, `lomutoBolumle`, `quickSortId`, `binarySearchId`, `idSiralaVeAra`, `modul3Menu`
- **Test ettiği bölümler:** Modül 3 menü testleri: 7/7 geçti.
- **Ortak çalışmalar:** Modül 1 katalog arayüzü ve ortak girdi işlevleri kullanılarak ana menüdeki Modül 3 girişi tamamlandı.

## 5. Öğrenci

- **Öğrenci No:** 202507012019
- **GitHub kullanıcı adı:** hhuseyinikiz27-collab
- **Yazdığı dosyalar:** `modul4_graf.cpp` (`modul4_graf.h` iskelette hazırdı)
- **Fonksiyonlar:** `modul4OrnekVeriYukle`, `yolEkle`, `birimNoOku`, `birimleriListele`, `matrisiYazdir`, `bfsGezinme`, `dfsGez`, `dfsGezinme`, `dijkstraEnKisaRota`, `modul4Menu`, `modul4Temizle`
- **Test ettiği bölümler:** Modül 4 – komşuluk matrisi (simetri), BFS, DFS, Dijkstra (0→5 = 290 m), başlangıç=hedef ve geçersiz birim no durumları (TEST_SENARYOLARI 4-1..4-6).
- **Ortak çalışmalar:** Modül 4, Modül 1'in katalog arayüzünden bağımsız; ortak girdi (`tamSayiOku`) ve ekran düzeni (`baslikYazdir`, `cizgiCiz`) altyapısı kullanıldı.
