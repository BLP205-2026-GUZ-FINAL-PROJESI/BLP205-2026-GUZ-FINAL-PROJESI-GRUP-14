// ============================================================================
//  modul3_siralama.cpp
//  Modul 3: Katalog kopyalari uzerinde siralama ve arama
//  Sorumlu: 4. Ogrenci
// ============================================================================
#include "modul3_siralama.h"
#include "modul1_kitap.h"
#include "ortak.h"

#include <iomanip>
#include <iostream>
#include <memory>

using namespace std;

namespace {
struct Sayac {
    long long karsilastirma = 0;
    long long hareket = 0;
};

Kitap* kitaplariDiziyeAktar(int boyut)
{
    Kitap* dizi = new Kitap[boyut];
    const KitapDugum* dugum = katalogBasi();
    for (int i = 0; i < boyut; ++i, dugum = dugum->next) {
        dizi[i] = dugum->veri;
    }
    return dizi;
}

void kitapTakasEt(Kitap& ilk, Kitap& ikinci)
{
    Kitap gecici = ilk;
    ilk = ikinci;
    ikinci = gecici;
}

Sayac bubbleSortSayfa(Kitap dizi[], int boyut)
{
    Sayac sayac;
    // Her turun sonunda en buyuk kalan kitap sag ucuna yerlesir.
    for (int son = boyut - 1; son > 0; --son) {
        bool takasOldu = false;
        for (int i = 0; i < son; ++i) {
            ++sayac.karsilastirma;
            if (dizi[i].sayfaSayisi > dizi[i + 1].sayfaSayisi) {
                kitapTakasEt(dizi[i], dizi[i + 1]);
                ++sayac.hareket;
                takasOldu = true;
            }
        }
        if (!takasOldu) {
            break;
        }
    }
    return sayac;
}

Sayac insertionSortSayfa(Kitap dizi[], int boyut)
{
    Sayac sayac;
    // Her adimda eldeki kitap, solundaki sirali bolume eklenir.
    for (int i = 1; i < boyut; ++i) {
        Kitap kitap = dizi[i];
        int konum = i;
        while (konum > 0) {
            ++sayac.karsilastirma;
            if (dizi[konum - 1].sayfaSayisi <= kitap.sayfaSayisi) {
                break;
            }
            dizi[konum] = dizi[konum - 1];
            ++sayac.hareket;
            --konum;
        }
        dizi[konum] = kitap;
    }
    return sayac;
}

void diziYazdir(const Kitap dizi[], int boyut, const char* baslik)
{
    baslikYazdir(baslik);
    kitapTabloBasligiYazdir();
    for (int i = 0; i < boyut; ++i) {
        kitapYazdir(dizi[i]);
    }
}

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

    // unique_ptr<Kitap[]> dizileri kapsam sonunda delete[] ile serbest birakir.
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

int lomutoBolumle(Kitap dizi[], int sol, int sag, Sayac& sayac)
{
    const int pivot = dizi[sag].id;
    int sinir = sol;
    for (int i = sol; i < sag; ++i) {
        ++sayac.karsilastirma;
        if (dizi[i].id <= pivot) {
            // Bir elemani kendisiyle takas etmiyoruz.
            if (sinir != i) {
                kitapTakasEt(dizi[sinir], dizi[i]);
                ++sayac.hareket;
            }
            ++sinir;
        }
    }
    if (sinir != sag) {
        kitapTakasEt(dizi[sinir], dizi[sag]);
        ++sayac.hareket;
    }
    return sinir;
}

void quickSortId(Kitap dizi[], int sol, int sag, Sayac& sayac)
{
    if (sol >= sag) {
        return;
    }
    const int pivotIndisi = lomutoBolumle(dizi, sol, sag, sayac);
    quickSortId(dizi, sol, pivotIndisi - 1, sayac);
    quickSortId(dizi, pivotIndisi + 1, sag, sayac);
}

void binarySearchId(const Kitap dizi[], int boyut, int hedefId)
{
    int sol = 0;
    int sag = boyut - 1;
    int adim = 0;
    while (sol <= sag) {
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

void idSiralaVeAra()
{
    const int boyut = katalogBoyutu();
    if (boyut == 0) {
        cout << "[!] Katalog bos. Aranacak kitap yok.\n";
        return;
    }

    // Ortak girdi kodu EOF'ta exit() cagirir. Statik sahip, o cikista da diziyi siler.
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
