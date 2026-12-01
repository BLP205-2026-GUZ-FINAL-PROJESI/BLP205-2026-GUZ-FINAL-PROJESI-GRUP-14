// ============================================================================
//  modul4_graf.cpp
//  Modul 4: Kampus rota analizi (graf)
//  Sorumlu: 5. Ogrenci
//
//  Kampusu yonsuz, agirlikli bir graf olarak modelliyoruz:
//    - Dugumler (vertex)  : 6 kampus birimi (0..5)
//    - Kenarlar (edge)    : birimler arasi yurunebilir yollar
//    - Agirlik (weight)   : yolun metre cinsinden uzunlugu
//  Grafi 2 boyutlu bir "komsuluk matrisi" (adjacency matrix) ile tutuyoruz.
//
//  Yapilan islemler ve zaman karmasikliklari (V = birim sayisi = 6):
//    Komsuluk matrisini yazdir ... O(V^2)
//    BFS / DFS gezinme ........... O(V^2)  (matris her dugumde V komsu tarar)
//    Dijkstra en kisa yol ........ O(V^2)
// ============================================================================
#include "modul4_graf.h"
#include "ortak.h"   // tamSayiOku(), baslikYazdir(), cizgiCiz()

#include <iostream>

using namespace std;

namespace {

// Kampusteki birim (dugum) sayisi. Matrisin ve tum yardimci dizilerin boyutu.
const int BIRIM_SAYISI = 6;

// 0 = dogrudan yol yok. Gercek yollarda mesafe her zaman pozitif oldugu icin
// 0'i "kenar yok" isareti olarak guvenle kullanabiliyoruz.
const int YOL_YOK = 0;

// Birimlerin tam adlari. Indis = birim numarasi (0..5).
const char* const BIRIM_ADLARI[BIRIM_SAYISI] = {
    "Merkez Kutuphane",
    "MYO Bilgisayar Laboratuvari",
    "Muhendislik Binasi",
    "Ogrenci Isleri",
    "Yemekhane ve Sosyal Alan",
    "Konferans Salonu"
};

// Matris tablosunu dar tutmak icin kisa kodlar. Indis = birim numarasi.
const char* const BIRIM_KISALTMA[BIRIM_SAYISI] = {
    "MK", "BL", "MB", "OI", "YS", "KS"
};

// Komsuluk matrisi: komsulukMatrisi[a][b] = a ile b arasindaki yolun metresi.
// Yonsuz graf oldugu icin matris simetriktir: [a][b] her zaman [b][a]'ya esit.
// Statik oldugu icin program boyunca tek kopya yasar, acilista otomatik 0'lanir.
int komsulukMatrisi[BIRIM_SAYISI][BIRIM_SAYISI];

// Iki birim arasina cift yonlu (simetrik) yol ekler.
// Tek cagri ile hem [a][b] hem [b][a] dolar; boylece matris simetrik kalir.
void yolEkle(int a, int b, int metre)
{
    komsulukMatrisi[a][b] = metre;
    komsulukMatrisi[b][a] = metre;
}

// Birim numarasini kullanicidan alir ve 0..5 araliginda dogrular.
// Gecerliyse numarayi, degilse -1 dondurur (cagiran islem -1'de islemi iptal eder).
int birimNoOku(const string& mesaj)
{
    const int no = tamSayiOku(mesaj);
    if (no < 0 || no >= BIRIM_SAYISI) {
        cout << "[!] Gecersiz bina numarasi. 0 ile " << (BIRIM_SAYISI - 1)
             << " arasinda bir deger girin.\n";
        return -1;
    }
    return no;
}

// Birim numaralarini ve adlarini listeler. Kullanici hangi no neye karsilik
// geliyor gormeden secim yapmasin diye menu islemlerinin basinda cagrilir.
void birimleriListele()
{
    baslikYazdir("KAMPUS BIRIMLERI");
    for (int i = 0; i < BIRIM_SAYISI; ++i) {
        cout << "  " << i << " - " << BIRIM_ADLARI[i]
             << " (" << BIRIM_KISALTMA[i] << ")\n";
    }
}

// Komsuluk matrisini basligi ve satir/sutun kisaltmalariyla tablo olarak yazar.
// Her hucre iki birim arasindaki mesafeyi, '.' ise dogrudan yol olmadigini gosterir.
void matrisiYazdir()
{
    baslikYazdir("KOMSULUK MATRISI (metre)");

    // Ust satir: sutun basliklari (birim kisaltmalari).
    cout << "      ";
    for (int j = 0; j < BIRIM_SAYISI; ++j) {
        cout << " " << BIRIM_KISALTMA[j] << "  ";
    }
    cout << "\n";

    // Her satir bir birimin diger tum birimlere olan mesafesini icerir.
    for (int i = 0; i < BIRIM_SAYISI; ++i) {
        cout << "  " << BIRIM_KISALTMA[i] << " ";
        for (int j = 0; j < BIRIM_SAYISI; ++j) {
            if (komsulukMatrisi[i][j] == YOL_YOK) {
                cout << "   . ";          // Dogrudan yol yok (ya da i == j).
            } else {
                cout.width(4);
                cout << komsulukMatrisi[i][j] << " ";
            }
        }
        cout << "\n";
    }

    // Kisaltmalarin acilimi, tablonun altinda hatirlatilir.
    cizgiCiz();
    cout << "Kisaltmalar: ";
    for (int i = 0; i < BIRIM_SAYISI; ++i) {
        cout << BIRIM_KISALTMA[i] << "=" << BIRIM_ADLARI[i];
        if (i < BIRIM_SAYISI - 1) {
            cout << ", ";
        }
    }
    cout << "\n";
}

// BFS (Breadth-First Search / Genislik Oncelikli Arama).
// Baslangic biriminden baslar; once tum dogrudan komsulari, sonra onlarin
// komsularini ziyaret eder. "Katman katman" yayilma icin FIFO bir kuyruk gerekir.
// STL yasak oldugu icin kuyrugu basit bir dizi + iki indis ile kendimiz yazdik.
// ziyaret[]: bir birimi kuyruga ikinci kez koymayi (sonsuz donguyu) engeller.
void bfsGezinme(int baslangic)
{
    bool ziyaret[BIRIM_SAYISI] = {false};

    // Dizi tabanli kuyruk: kuyruk[bas..son-1] siradaki birimleri tutar.
    // bas kuyrugun onu (cikis), son kuyrugun arkasi (giris) indisidir.
    int kuyruk[BIRIM_SAYISI];
    int bas = 0;
    int son = 0;

    // Baslangici kuyruga koy ve ziyaret edildi olarak isaretle (enqueue).
    kuyruk[son++] = baslangic;
    ziyaret[baslangic] = true;

    cout << "BFS ziyaret sirasi (" << BIRIM_ADLARI[baslangic] << "'den): ";
    bool ilk = true;
    while (bas < son) {
        const int simdiki = kuyruk[bas++];   // dequeue: kuyrugun onunden al.

        if (!ilk) {
            cout << " -> ";
        }
        cout << BIRIM_ADLARI[simdiki];
        ilk = false;

        // Komsulari kucuk indisten buyuge tara ki sonuc her zaman ayni olsun.
        for (int komsu = 0; komsu < BIRIM_SAYISI; ++komsu) {
            if (komsulukMatrisi[simdiki][komsu] != YOL_YOK && !ziyaret[komsu]) {
                ziyaret[komsu] = true;       // Tekrar eklenmesini onle.
                kuyruk[son++] = komsu;       // enqueue: kuyrugun arkasina ekle.
            }
        }
    }
    cout << "\n";
}

// DFS'nin ozyinelemeli cekirdegi. Bir birime girer, onu yazdirir ve ilk
// ziyaret edilmemis komsusuna "dalar"; o dal bitince bir sonraki komsuya gecer.
// Ozyineleme yiginin (call stack) kendisi LIFO davranisini saglar.
void dfsGez(int simdiki, bool ziyaret[], bool& ilk)
{
    ziyaret[simdiki] = true;
    if (!ilk) {
        cout << " -> ";
    }
    cout << BIRIM_ADLARI[simdiki];
    ilk = false;

    // Komsulari kucuk indisten buyuge tara (tahmin edilebilir sira).
    for (int komsu = 0; komsu < BIRIM_SAYISI; ++komsu) {
        if (komsulukMatrisi[simdiki][komsu] != YOL_YOK && !ziyaret[komsu]) {
            dfsGez(komsu, ziyaret, ilk);     // Bu komsudan derinlemesine devam et.
        }
    }
}

// DFS (Depth-First Search / Derinlik Oncelikli Arama) baslaticisi.
void dfsGezinme(int baslangic)
{
    bool ziyaret[BIRIM_SAYISI] = {false};
    bool ilk = true;
    cout << "DFS ziyaret sirasi (" << BIRIM_ADLARI[baslangic] << "'den): ";
    dfsGez(baslangic, ziyaret, ilk);
    cout << "\n";
}

// "Sonsuz" mesafe: hic ulasilmamis birimleri isaretler. Gercek mesafeler
// (en fazla 6 birim x birkac yuz metre) bunun yanina bile yaklasamaz.
const int SONSUZ = 1000000000;

// Dijkstra en kisa yol algoritmasi (O(V^2), komsuluk matrisi surumu).
// Negatif agirlik olmadigi surece, baslangictan her birime giden en kisa
// (toplam en az metreli) yolu bulur. Burada baslangic -> hedef rotasini cizer.
//   mesafe[i] : baslangictan i'ye bulunan en kisa mesafe (basta SONSUZ)
//   ziyaret[i]: i'nin en kisa mesafesi kesinlesti mi
//   onceki[i] : en kisa yolda i'den hemen onceki birim (rotayi geri kurmak icin)
void dijkstraEnKisaRota(int baslangic, int hedef)
{
    int mesafe[BIRIM_SAYISI];
    bool ziyaret[BIRIM_SAYISI];
    int onceki[BIRIM_SAYISI];

    // Baslangic durumu: her yer sonsuz uzaklikta, hicbir yer ziyaret edilmemis.
    for (int i = 0; i < BIRIM_SAYISI; ++i) {
        mesafe[i] = SONSUZ;
        ziyaret[i] = false;
        onceki[i] = -1;        // -1 = oncesi yok (henuz yol bulunmadi).
    }
    mesafe[baslangic] = 0;     // Baslangicin kendine mesafesi sifir.

    // Her turda, mesafesi kesinlesmemis birimlerden en yakinini sec.
    for (int adim = 0; adim < BIRIM_SAYISI; ++adim) {
        int en = -1;
        for (int i = 0; i < BIRIM_SAYISI; ++i) {
            if (!ziyaret[i] && (en == -1 || mesafe[i] < mesafe[en])) {
                en = i;
            }
        }

        // Kalan birimlerin hepsi erisilemez ise (hedefe yol yok) dur.
        if (en == -1 || mesafe[en] == SONSUZ) {
            break;
        }
        ziyaret[en] = true;    // Bu birimin en kisa mesafesi artik kesin.

        // Secilen birim uzerinden komsularina daha kisa yol var mi? ("gevsetme")
        for (int komsu = 0; komsu < BIRIM_SAYISI; ++komsu) {
            const int kenar = komsulukMatrisi[en][komsu];
            if (kenar != YOL_YOK && !ziyaret[komsu]
                && mesafe[en] + kenar < mesafe[komsu]) {
                mesafe[komsu] = mesafe[en] + kenar;   // Daha kisa yol bulundu.
                onceki[komsu] = en;                   // Bu yolda komsu'dan onceki = en.
                cout << "  [guncelleme] " << BIRIM_ADLARI[komsu]
                     << " icin yeni en kisa mesafe: " << mesafe[komsu]
                     << " m (" << BIRIM_ADLARI[en] << " uzerinden)\n";
            }
        }
    }

    // Hedefe hic ulasilamadiysa mesafe[hedef] hala SONSUZ'dur.
    if (mesafe[hedef] == SONSUZ) {
        cout << "[!] " << BIRIM_ADLARI[baslangic] << " -> " << BIRIM_ADLARI[hedef]
             << " arasinda yol bulunamadi.\n";
        return;
    }

    // Rotayi onceki[] dizisinden hedeften baslangica dogru geri kurup
    // sonra ters cevirerek baslangictan hedefe sirayla yazdiriyoruz.
    int rota[BIRIM_SAYISI];
    int uzunluk = 0;
    for (int b = hedef; b != -1; b = onceki[b]) {
        rota[uzunluk++] = b;
    }

    baslikYazdir("EN KISA ROTA (DIJKSTRA)");
    cout << "Toplam mesafe: " << mesafe[hedef] << " metre\n";
    cout << "Rota: ";
    for (int i = uzunluk - 1; i >= 0; --i) {
        cout << BIRIM_ADLARI[rota[i]];
        if (i > 0) {
            cout << " -> ";
        }
    }
    cout << "\n";
}

} // namespace

// Acilista (main icinden) bir kez cagrilir ve kampus haritasini kurar.
// Mesafeler gercekci secildi; her birimin en az iki komsusu var ve graf baglantili.
void modul4OrnekVeriYukle()
{
    yolEkle(0, 1, 120);   // Merkez Kutuphane   - MYO Bilgisayar Lab.
    yolEkle(0, 2, 200);   // Merkez Kutuphane   - Muhendislik Binasi
    yolEkle(0, 4, 150);   // Merkez Kutuphane   - Yemekhane
    yolEkle(1, 2, 90);    // Bilgisayar Lab.    - Muhendislik Binasi
    yolEkle(1, 3, 160);   // Bilgisayar Lab.    - Ogrenci Isleri
    yolEkle(2, 5, 110);   // Muhendislik Binasi - Konferans Salonu
    yolEkle(3, 4, 130);   // Ogrenci Isleri     - Yemekhane
    yolEkle(3, 5, 170);   // Ogrenci Isleri     - Konferans Salonu
    yolEkle(4, 5, 140);   // Yemekhane          - Konferans Salonu
}

// Modul 4 ana menusu. Kullanici 0 secene kadar doner.
void modul4Menu()
{
    while (true) {
        baslikYazdir("MODUL 4 - KAMPUS ROTA ANALIZI (GRAF)");
        cout << "  1. Kampus Binalari Komsuluk Matrisini Goruntule (2B Dizi)\n"
             << "  2. Graf BFS (Genislik Oncelikli Arama) Gezinmesi\n"
             << "  3. Graf DFS (Derinlik Oncelikli Arama) Gezinmesi\n"
             << "  4. Iki Kampus Binasi Arasi En Kisa Rota (Dijkstra Algoritmasi)\n"
             << "  0. Ana Menuye Don\n";
        cizgiCiz();

        switch (tamSayiOku("Seciminiz: ")) {
            case 1:
                birimleriListele();
                matrisiYazdir();
                break;
            case 2: {
                birimleriListele();
                const int baslangic = birimNoOku("BFS baslangic birimi no: ");
                if (baslangic != -1) {
                    bfsGezinme(baslangic);
                }
                break;
            }
            case 3: {
                birimleriListele();
                const int baslangic = birimNoOku("DFS baslangic birimi no: ");
                if (baslangic != -1) {
                    dfsGezinme(baslangic);
                }
                break;
            }
            case 4: {
                birimleriListele();
                const int baslangic = birimNoOku("Baslangic birimi no: ");
                if (baslangic == -1) {
                    break;
                }
                const int hedef = birimNoOku("Hedef birim no: ");
                if (hedef == -1) {
                    break;
                }
                if (baslangic == hedef) {
                    cout << "[i] Baslangic ve hedef ayni birim: "
                         << BIRIM_ADLARI[hedef] << ". Mesafe: 0 metre.\n";
                    break;
                }
                dijkstraEnKisaRota(baslangic, hedef);
                break;
            }
            case 0:
                return;
            default:
                cout << "[!] Gecersiz secim. Lutfen 0-4 arasinda bir deger girin.\n";
        }
    }
}

// Cikista (main icinden) cagrilir. Komsuluk matrisi statik bir dizi oldugu icin
// new/delete ile bellek ayirmadik; dizi program sonunda otomatik serbest kalir.
// Bu yuzden burada elle temizlenecek bir sey yok.
void modul4Temizle()
{
}
