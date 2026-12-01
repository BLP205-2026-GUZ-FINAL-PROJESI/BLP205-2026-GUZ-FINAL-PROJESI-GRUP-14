// ============================================================================
//  modul3_siralama.cpp
//  Modul 3: Katalog kopyalari uzerinde siralama ve arama
//  Sorumlu: 4. Ogrenci
//
//  Siralama ve arama dizi uzerinde yapilir; bu yuzden once Modul 1A'daki
//  bagli liste bir diziye kopyalanir (siralama sirasinda orijinal katalog
//  bozulmasin diye). Her islem sonunda dizi delete[] / unique_ptr ile silinir.
//
//  Algoritmalar ve zaman karmasikliklari (n = kitap sayisi):
//    Bubble Sort ........ en kotu/ortalama O(n^2), sirali dizide O(n)
//    Insertion Sort ..... en kotu/ortalama O(n^2), neredeyse sirali dizide O(n)
//    Quick Sort ......... ortalama O(n log n), en kotu (kotu pivot) O(n^2)
//    Binary Search ...... O(log n)  (yalnizca SIRALI dizide calisir)
// ============================================================================
#include "modul3_siralama.h"
#include "modul1_kitap.h"   // Kitap, KitapDugum, katalogBasi(), katalogBoyutu(), kitapYazdir()
#include "ortak.h"          // tamSayiOku(), baslikYazdir(), cizgiCiz()

#include <iomanip>          // setw, left (karsilastirma tablosunu hizalamak icin)
#include <iostream>
#include <memory>           // unique_ptr (diziyi otomatik delete[] etmek icin)

using namespace std;

namespace {
// Bir algoritmanin yaptigi is miktarini olcer. Boylece Bubble ile Insertion'i
// ayni veride somut sayilarla (kac karsilastirma, kac tasima) karsilastirabiliriz.
struct Sayac {
    long long karsilastirma = 0;   // Kac kez iki kitap kiyaslandi
    long long hareket = 0;         // Kac kez eleman tasindi (takas / kaydirma)
};

// Bagli listedeki kitaplari new Kitap[boyut] ile ayrilan bir diziye kopyalar.
// Neden dizi? Siralama ve ikili arama indisle (dizi[i]) rastgele erisim ister;
// bagli listede bu O(n)'dir, dizide O(1). Donen dizinin silinmesi cagirana aittir.
Kitap* kitaplariDiziyeAktar(int boyut)
{
    Kitap* dizi = new Kitap[boyut];
    const KitapDugum* dugum = katalogBasi();
    // Listeyi bir kez bastan sona gezip her kitabi sirayla diziye yaz. O(n)
    for (int i = 0; i < boyut; ++i, dugum = dugum->next) {
        dizi[i] = dugum->veri;
    }
    return dizi;
}

// Iki kitabi yer degistirir. std::swap yasak oldugu icin kendi takasimizi
// gecici bir kopya uzerinden yapiyoruz (uc atama).
void kitapTakasEt(Kitap& ilk, Kitap& ikinci)
{
    Kitap gecici = ilk;
    ilk = ikinci;
    ikinci = gecici;
}

// Bubble Sort: sayfa sayisina gore kucukten buyuge siralar.
// Dis dongu her turda sirali bolumu bir saga buyutur; ic dongu komsu ciftleri
// kiyaslayip ters duranlari takas eder. En buyuk eleman her turda saga "kabarir".
// takasOldu bayragi: bir tur boyunca hic takas olmadiysa dizi sirali demektir,
// erken cikariz; bu da zaten sirali dizide karmasikligi O(n)'e dusurur.
Sayac bubbleSortSayfa(Kitap dizi[], int boyut)
{
    Sayac sayac;
    // Her turun sonunda en buyuk kalan kitap sag ucuna yerlesir.
    for (int son = boyut - 1; son > 0; --son) {
        bool takasOldu = false;
        for (int i = 0; i < son; ++i) {
            ++sayac.karsilastirma;                       // Her kiyasi say.
            if (dizi[i].sayfaSayisi > dizi[i + 1].sayfaSayisi) {
                kitapTakasEt(dizi[i], dizi[i + 1]);
                ++sayac.hareket;                         // Her takasi say.
                takasOldu = true;
            }
        }
        if (!takasOldu) {
            break;   // Bu turda hic takas yok -> dizi zaten sirali, dur.
        }
    }
    return sayac;
}

// Insertion Sort: sayfa sayisina gore kucukten buyuge siralar.
// Diziyi "sol tarafi sirali" tutar; her adimda siradaki kitabi (kitap) alir ve
// solundaki sirali bolumde dogru yerine kaydirarak yerlestirir. Kaydirma:
// kitaptan buyuk elemanlari bir saga iteriz, acilan bosluga kitabi koyariz.
Sayac insertionSortSayfa(Kitap dizi[], int boyut)
{
    Sayac sayac;
    // Her adimda eldeki kitap, solundaki sirali bolume eklenir.
    for (int i = 1; i < boyut; ++i) {
        Kitap kitap = dizi[i];   // Yerlestirilecek eleman kenara alinir.
        int konum = i;
        while (konum > 0) {
            ++sayac.karsilastirma;
            if (dizi[konum - 1].sayfaSayisi <= kitap.sayfaSayisi) {
                break;   // Soldaki eleman kucuk/esit -> dogru yer bulundu.
            }
            dizi[konum] = dizi[konum - 1];   // Buyuk elemani bir saga kaydir.
            ++sayac.hareket;
            --konum;
        }
        dizi[konum] = kitap;     // Acilan dogru yere kitabi yerlestir.
    }
    return sayac;
}

// Verilen diziyi baslik ve tablo basligiyla ekrana dizer (salt okunur).
void diziYazdir(const Kitap dizi[], int boyut, const char* baslik)
{
    baslikYazdir(baslik);
    kitapTabloBasligiYazdir();
    for (int i = 0; i < boyut; ++i) {
        kitapYazdir(dizi[i]);
    }
}

// Menu 1: ayni katalogu Bubble ve Insertion ile ayri ayri siralar ve is
// miktarlarini (karsilastirma/tasima) bir tabloda karsilastirir.
void sayfaSiralamalariniKarsilastir()
{
    const int boyut = katalogBoyutu();
    if (boyut == 0) {
        cout << "[!] Katalog bos. Siralanacak kitap yok.\n";
        return;
    }
    if (boyut == 1) {
        cout << "[!] Katalogda tek kitap var. Karsilastirma icin en az iki kitap gerekli.\n";
        return;
    }

    // Iki algoritma AYRI kopyalar uzerinde calismali; yoksa ilki diziyi siralar,
    // ikincisi zaten sirali diziyi alir ve karsilastirma adaletsiz olur.
    // unique_ptr<Kitap[]> fonksiyondan cikarken diziyi otomatik delete[] eder
    // (erken return'lerde bile bellek sizmaz).
    unique_ptr<Kitap[]> bubble(kitaplariDiziyeAktar(boyut));
    unique_ptr<Kitap[]> insertion(kitaplariDiziyeAktar(boyut));
    diziYazdir(bubble.get(), boyut, "Orijinal katalog sirasi");
    const Sayac bubbleSayac = bubbleSortSayfa(bubble.get(), boyut);
    const Sayac insertionSayac = insertionSortSayfa(insertion.get(), boyut);
    diziYazdir(bubble.get(), boyut, "Bubble Sort sonucu");
    diziYazdir(insertion.get(), boyut, "Insertion Sort sonucu");

    baslikYazdir("Siralama karsilastirmasi");
    const ios::fmtflags eskiBicim = cout.flags();
    cout << left << setw(20) << "Algoritma" << setw(18) << "Karsilastirma"
         << "Takas/Kaydirma\n"
         << setw(20) << "Bubble Sort" << setw(18) << bubbleSayac.karsilastirma
         << bubbleSayac.hareket << " takas\n"
         << setw(20) << "Insertion Sort" << setw(18) << insertionSayac.karsilastirma
         << insertionSayac.hareket << " kaydirma\n";
    cout.flags(eskiBicim);
}

// Lomuto bolumleme: son elemani (dizi[sag]) pivot alir. [sol, sag) araligini
// gezer; pivottan kucuk/esit elemanlari dizinin soluna toplar. 'sinir', kucuk
// elemanlarin bitis noktasini isaret eder. Sonda pivot 'sinir' konumuna getirilir;
// boylece pivot nihai yerine oturur ve donen indis pivotun son konumudur.
int lomutoBolumle(Kitap dizi[], int sol, int sag, Sayac& sayac)
{
    const int pivot = dizi[sag].id;
    int sinir = sol;   // dizi[sol..sinir-1] pivottan kucuk/esit olanlar.
    for (int i = sol; i < sag; ++i) {
        ++sayac.karsilastirma;
        if (dizi[i].id <= pivot) {
            // Bir elemani kendisiyle takas etmiyoruz (gereksiz tasimayi onler).
            if (sinir != i) {
                kitapTakasEt(dizi[sinir], dizi[i]);
                ++sayac.hareket;
            }
            ++sinir;
        }
    }
    // Pivotu (sag) kucukler bolumunun hemen arkasina (sinir) yerlestir.
    if (sinir != sag) {
        kitapTakasEt(dizi[sinir], dizi[sag]);
        ++sayac.hareket;
    }
    return sinir;   // Pivotun kesinlesmis konumu.
}

// Quick Sort: ID'ye gore kucukten buyuge siralar (ozyinelemeli).
// Diziyi pivot etrafinda ikiye boler, sonra iki yariyi ayni yontemle siralar.
// Pivot dengeli bolerse O(n log n); hep en kotu pivot secilirse O(n^2).
void quickSortId(Kitap dizi[], int sol, int sag, Sayac& sayac)
{
    if (sol >= sag) {
        return;   // Sifir veya tek elemanli parca zaten siralidir (ozyineleme tabani).
    }
    const int pivotIndisi = lomutoBolumle(dizi, sol, sag, sayac);
    quickSortId(dizi, sol, pivotIndisi - 1, sayac);   // Pivotun solundaki parca.
    quickSortId(dizi, pivotIndisi + 1, sag, sayac);   // Pivotun sagindaki parca.
}

// Binary Search (ikili arama): SIRALI dizide hedefId'yi arar. Her adimda
// araligin ortasina bakar; hedef ortadan kucukse sag yari, buyukse sol yari
// elenir. Arama araligi her adimda yariya indigi icin karmasiklik O(log n).
void binarySearchId(const Kitap dizi[], int boyut, int hedefId)
{
    int sol = 0;
    int sag = boyut - 1;
    int adim = 0;
    while (sol <= sag) {
        // orta'yi "sol + (sag-sol)/2" ile hesapliyoruz; "(sol+sag)/2" buyuk
        // dizilerde tasma (overflow) yapabilir, bu bicim guvenlidir.
        const int orta = sol + (sag - sol) / 2;
        const int bakilanId = dizi[orta].id;
        cout << "Adim " << ++adim << ": sol=" << sol << ", orta=" << orta
             << ", sag=" << sag << ", bakilan ID=" << bakilanId << '\n';
        if (bakilanId == hedefId) {
            cout << "[OK] ID " << hedefId << " bulundu. Toplam adim: " << adim << '\n';
            kitapTabloBasligiYazdir();
            kitapYazdir(dizi[orta]);
            return;
        }
        if (bakilanId < hedefId) {
            sol = orta + 1;
        } else {
            sag = orta - 1;
        }
    }
    cout << "[!] ID " << hedefId << " bulunamadi. Toplam adim: " << adim << '\n';
}

// Menu 2: once Quick Sort ile ID'ye gore siralar, sonra kullanicidan ID alip
// o sirali dizide Binary Search yapar. Binary Search sirali dizi gerektirdigi
// icin siralama aramadan ONCE yapilmak zorundadir.
void idSiralaVeAra()
{
    const int boyut = katalogBoyutu();
    if (boyut == 0) {
        cout << "[!] Katalog bos. Aranacak kitap yok.\n";
        return;
    }

    // Diziyi neden 'static unique_ptr'? Ortak girdi kodu EOF (Ctrl+Z) gorunce
    // exit() cagirir ve bu fonksiyondan normal donus olmaz. Yerel bir dizi o
    // anda delete edilemez (bellek sizar). Statik unique_ptr program kapanirken
    // otomatik silinir; ayrica her cagride reset() ile eski dizi serbest kalir.
    static unique_ptr<Kitap[]> dizi;
    dizi.reset(kitaplariDiziyeAktar(boyut));
    Sayac sayac;
    quickSortId(dizi.get(), 0, boyut - 1, sayac);
    diziYazdir(dizi.get(), boyut, "Quick Sort sonucu (ID sirasi)");
    cout << "Karsilastirma: " << sayac.karsilastirma
         << " | Takas: " << sayac.hareket << '\n';

    do {
        const int hedefId = tamSayiOku("Aranacak kitap ID'si: ");
        binarySearchId(dizi.get(), boyut, hedefId);
    } while (tamSayiOku("Baska ID aramak ister misiniz? (1: Evet, 0: Hayir): ", 0, 1) == 1);
    dizi.reset();
}
}

void modul3Menu()
{
    while (true) {
        baslikYazdir("MODUL 3 - SIRALAMA VE ARAMA");
        cout << "  1. Bubble Sort vs Insertion Sort (Sayfa Sayisina Gore)\n"
             << "  2. Quick Sort (ID'ye Gore) ve Binary Search (Ikili Arama)\n"
             << "  0. Ana Menuye Don\n";
        cizgiCiz();

        switch (tamSayiOku("Seciminiz: ")) {
        case 1:
            sayfaSiralamalariniKarsilastir();
            break;
        case 2:
            idSiralaVeAra();
            break;
        case 0:
            return;
        default:
            cout << "[!] Gecersiz secim. Lutfen 0-2 arasinda bir deger girin.\n";
        }
    }
}
