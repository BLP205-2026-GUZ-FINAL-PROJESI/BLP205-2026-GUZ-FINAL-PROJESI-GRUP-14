// Modul 3: Katalog kopyalari uzerinde siralama ve arama.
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
}

void modul3Menu()
{
    while (true) {
        baslikYazdir("Modul 3 - Siralama ve Arama");
        cout << "1. Bubble Sort vs Insertion Sort (Sayfa Sayisina Gore)\n"
             << "2. Quick Sort (ID'ye Gore) ve Binary Search (Ikili Arama)\n"
             << "0. Ana Menuye Don\n";

        switch (tamSayiOku("Seciminiz: ")) {
        case 1:
            sayfaSiralamalariniKarsilastir();
            break;
        case 2:
            cout << "[!] Bu secenek sonraki adimda eklenecek.\n";
            break;
        case 0:
            return;
        default:
            cout << "[!] Gecersiz secim.\n";
        }
    }
}
