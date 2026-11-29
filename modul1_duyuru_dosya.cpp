// ============================================================================
//  modul1_duyuru_dosya.cpp
//  Modul 1B: Duyuru panosu (dairesel bagli liste) ve dosya islemleri
//  Sorumlu: 2. Ogrenci
//
//  Yapilan islemler ve zaman karmasikliklari:
//    Sona duyuru ekle .......... O(1) baglama, O(m) metin kopyalama
//    Duyurulari bir tur listele  O(n + t)
//    Duyuru listesini temizle .. O(n)
//    Dort sabit ornek yukle .... O(1)
//    Kitap kaydini ayir ........ O(s)
//    Katalogu yaz / oku ........ O(b)
//
//  n: duyuru sayisi, m: yeni duyurunun uzunlugu, t: tum duyuru metinlerinin
//  toplam uzunlugu, s: kayit satirinin uzunlugu, b: dosyanin bayt sayisi.
// ============================================================================
#include "modul1_duyuru_dosya.h"
#include "modul1_kitap.h"   // katalogBasi(), kitapTabloBasligiYazdir(), kitapYazdir()
#include "ortak.h"          // tamSayiOku(), metinOku()

#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

namespace {

struct DuyuruDugum {
    size_t numara;
    string metin;
    DuyuruDugum* next;
};

DuyuruDugum* son = nullptr;   // Liste doluyken son->next ilk dugumdur.

// Metni yeni dugume kopyalar O(m), dugumu son isaretcisiyle sona baglar O(1).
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

// Ilk dugume donene kadar her duyuruyu bir kez yazdirir. O(n + t)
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

// Sabit uzunluktaki dort ornek duyuruyu sona ekler. O(1)
void duyuruOrnekVeriYukle()
{
    sonaDuyuruEkle("Kutuphane hafta ici 09.00-18.00 saatleri arasinda aciktir.");
    sonaDuyuruEkle("Odunc kitaplarinizi iade tarihinden once teslim edin.");
    sonaDuyuruEkle("Yeni kitaplar giris katinda sergileniyor.");
    sonaDuyuruEkle("Sinav haftasinda grup calisma odalari icin rezervasyon yapin.");
}

// Secime gore duyuru ekler O(m), bir tur listeler O(n + t) veya geri doner O(1).
void duyuruMenu()
{
    while (true) {
        baslikYazdir("DUYURU PANOSU");
        cout << "  1. Duyuru Ekle\n"
             << "  2. Duyurulari Listele (bir tam tur)\n"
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

// Dairesel bagi kirar ve n dugumu sirayla siler. O(n)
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

namespace {

const char KATALOG_DOSYASI[] = "katalog.txt";

// Kitap listesini bir kez gezer ve her kitabi bir satira yazar. O(b)
bool kataloguDosyayaYaz()
{
    const KitapDugum* dugum = katalogBasi();
    if (dugum == nullptr) {
        cout << "[!] Katalog bos. Dosyaya yazilacak kitap yok.\n"
             << "Yazilan kayit sayisi: 0\n";
        return false;
    }

    ofstream dosya(KATALOG_DOSYASI);
    if (!dosya) {
        cout << "[!] Dosya yazmak icin acilamadi: " << KATALOG_DOSYASI << "\n";
        return false;
    }

    size_t yazilan = 0;
    for (; dugum != nullptr && dosya; dugum = dugum->next) {
        const Kitap& kitap = dugum->veri;
        dosya << kitap.id << '|' << kitap.ad << '|' << kitap.yazar
              << '|' << kitap.sayfaSayisi << '\n';
        ++yazilan;
    }

    dosya.close();
    if (!dosya) {
        cout << "[!] Dosya yazilirken hata olustu: " << KATALOG_DOSYASI << "\n";
        return false;
    }

    cout << "[OK] Katalog dosyaya yazildi: " << KATALOG_DOSYASI << "\n"
         << "Yazilan kayit sayisi: " << yazilan << "\n";
    return true;
}

// Alanin tek bir pozitif tam sayi icerdigini denetler. O(alan uzunlugu)
bool pozitifTamSayiOku(const string& alan, int& deger)
{
    istringstream akis(alan);
    char fazlalik;
    return (akis >> deger) && deger > 0 && !(akis >> fazlalik);
}

// Satiri alanlarina ayirir ve kitap bilgilerini dogrular. O(s)
bool kitapSatiriniAyir(const string& satir, Kitap& kitap)
{
    istringstream kayit(satir);
    string id;
    string sayfaSayisi;

    // Son alanin tumunu oku. Fazladan ayirac varsa sayi denetimi reddeder.
    if (!getline(kayit, id, '|') || !getline(kayit, kitap.ad, '|')
        || !getline(kayit, kitap.yazar, '|') || !getline(kayit, sayfaSayisi)) {
        return false;
    }

    const char bosluklar[] = " \t\r\n\f\v";
    return kitap.ad.find_first_not_of(bosluklar) != string::npos
        && kitap.yazar.find_first_not_of(bosluklar) != string::npos
        && pozitifTamSayiOku(id, kitap.id)
        && pozitifTamSayiOku(sayfaSayisi, kitap.sayfaSayisi);
}

// Dosyayi satir satir okur, gecerli kitaplari gosterir, bozuk satirlari atlar. O(b)
void kataloguDosyadanOkuVeGoster()
{
    ifstream dosya(KATALOG_DOSYASI);
    if (!dosya) {
        cout << "[!] Dosya bulunamadi veya acilamadi: " << KATALOG_DOSYASI << "\n";
        return;
    }

    baslikYazdir("DOSYADAKI KITAPLAR");
    kitapTabloBasligiYazdir();
    size_t satirNo = 0;
    size_t okunan = 0;
    string satir;
    while (getline(dosya, satir)) {
        ++satirNo;
        Kitap kitap;
        if (!kitapSatiriniAyir(satir, kitap)) {
            cout << "[!] Bozuk satir atlandi (satir " << satirNo << ").\n";
            continue;
        }
        kitapYazdir(kitap);
        ++okunan;
    }

    if (dosya.bad() || !dosya.eof()) {
        cout << "[!] Dosya okunurken hata olustu: " << KATALOG_DOSYASI << "\n";
    } else if (okunan == 0) {
        cout << "[!] Dosyada gecerli kitap kaydi yok.\n";
    }
    cout << "Okunan kayit sayisi: " << okunan << "\n";
}

} // namespace

// Tek secimde katalogu yazar, okur veya ikisini yapar O(b); geri donus O(1).
void dosyaIslemleriMenu()
{
    while (true) {
        baslikYazdir("DOSYA ISLEMLERI");
        cout << "  1. Katalogu Dosyaya Yaz (ofstream)\n"
             << "  2. Dosyadan Oku ve Goster (ifstream)\n"
             << "  3. Yaz ve Hemen Geri Oku\n"
             << "  0. Geri Don\n";
        cizgiCiz();

        switch (tamSayiOku("Seciminiz: ", 0, 3)) {
            case 1: kataloguDosyayaYaz(); break;
            case 2: kataloguDosyadanOkuVeGoster(); break;
            case 3:
                if (kataloguDosyayaYaz()) {
                    kataloguDosyadanOkuVeGoster();
                }
                break;
            case 0: return;
        }
    }
}
