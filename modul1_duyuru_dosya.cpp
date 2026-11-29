// ============================================================================
//  modul1_duyuru_dosya.cpp
//  Modul 1B: Duyuru panosu (dairesel bagli liste) ve dosya islemleri
//  Sorumlu: 2. Ogrenci
//
// ============================================================================
#include "modul1_duyuru_dosya.h"
#include "modul1_kitap.h"   // katalogBasi(), kitapTabloBasligiYazdir(), kitapYazdir()
#include "ortak.h"          // tamSayiOku(), metinOku()

#include <cstddef>
#include <iostream>
#include <string>

using namespace std;

namespace {

struct DuyuruDugum {
    size_t numara;
    string metin;
    DuyuruDugum* next;
};

DuyuruDugum* son = nullptr;   // Liste doluyken son->next ilk dugumdur.

size_t sonaDuyuruEkle(const string& metin)
{
    const size_t numara = (son == nullptr) ? 1 : son->numara + 1;
    DuyuruDugum* yeni = new DuyuruDugum{numara, metin, nullptr};

    if (son == nullptr) {
        yeni->next = yeni;   // Ilk dugum kendi uzerine kapanir.
    } else {
        yeni->next = son->next;
        son->next = yeni;
    }
    son = yeni;
    return numara;
}

void duyurulariListele()
{
    baslikYazdir("DUYURULAR");
    if (son == nullptr) {
        cout << "[!] Henuz duyuru yok.\n";
        return;
    }

    const DuyuruDugum* ilk = son->next;
    const DuyuruDugum* gezici = ilk;
    do {
        cout << "[" << gezici->numara << "] " << gezici->metin << "\n";
        gezici = gezici->next;
    } while (gezici != ilk);
    cout << "Baslangic dugumune geri donuldu.\n";
}

} // namespace

void duyuruOrnekVeriYukle()
{
    sonaDuyuruEkle("Kutuphane hafta ici 09.00-18.00 saatleri arasinda aciktir.");
    sonaDuyuruEkle("Odunc kitaplarinizi iade tarihinden once teslim edin.");
    sonaDuyuruEkle("Yeni kitaplar giris katinda sergileniyor.");
    sonaDuyuruEkle("Sinav haftasinda grup calisma odalari icin rezervasyon yapin.");
}

void duyuruMenu()
{
    while (true) {
        baslikYazdir("DUYURU PANOSU");
        cout << "  1. Ekle\n"
             << "  2. Listele\n"
             << "  0. Geri Don\n";
        cizgiCiz();

        switch (tamSayiOku("Seciminiz: ", 0, 2)) {
            case 1: {
                const string metin = metinOku("Duyuru metni: ");
                const size_t numara = sonaDuyuruEkle(metin);
                cout << "[+] " << numara << " numarali duyuru eklendi.\n";
                break;
            }
            case 2: duyurulariListele(); break;
            case 0: return;
        }
    }
}

void duyurulariTemizle()
{
    DuyuruDugum* gezici = nullptr;
    if (son != nullptr) {
        gezici = son->next;
        son->next = nullptr;   // Daireyi kir ve listeyi bastan sil.
        son = nullptr;
    }

    size_t silinen = 0;
    while (gezici != nullptr) {
        DuyuruDugum* sonraki = gezici->next;
        delete gezici;
        gezici = sonraki;
        ++silinen;
    }
    cout << "[OK] Modul 1B - Duyuru panosu: " << silinen << " dugum silindi (delete).\n";
}

void dosyaIslemleriMenu()
{
    // TODO (2. ogrenci): katalog.txt dosyasina yazma (ofstream) ve okuma (ifstream).
    cout << "\n[!] Dosya islemleri henuz eklenmedi (Modul 1B - 2. ogrenci).\n";
}
