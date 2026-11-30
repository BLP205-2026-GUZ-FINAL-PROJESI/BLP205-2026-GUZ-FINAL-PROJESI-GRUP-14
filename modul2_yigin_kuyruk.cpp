// ============================================================================
//  modul2_yigin_kuyruk.cpp
//  Modul 2: Yigin (islem gecmisi) ve kuyruk (odunc bekleme sirasi)
//  Sorumlu: 3. Ogrenci
// ============================================================================
#include "modul2_yigin_kuyruk.h"
#include "ortak.h"

#include <iostream>

using namespace std;

struct IslemDugumu {
    string aciklama;
    IslemDugumu* next;   // Gecmisteki bir onceki islem
};

// Top her zaman en yeni kaydi gosterir. Bos yiginda top nullptr olur.
static IslemDugumu* top = nullptr;
static int yiginSayisi = 0;

// Yeni dugumu eski tepeye baglayip top'u yeni dugume tasiriz.
// Listenin kalanina dokunmadigimiz icin baglama islemi O(1).
static void yiginPush(const string& aciklama)
{
    top = new IslemDugumu{aciklama, top};
    yiginSayisi++;
}

static void yiginPop()
{
    if (top == nullptr) {
        cout << "[!] Islem gecmisi yigini bos. Cikarilacak kayit yok.\n";
        return;
    }

    // Pop, islem gecmisinin tepesindeki kaydi siler.
    IslemDugumu* silinen = top;
    cout << "[OK] Yigindan cikarilan kayit: " << silinen->aciklama << "\n";

    // Eski dugumu silmeden once next'i aliriz. Tek kayit varsa next nullptr'dir.
    top = silinen->next;
    delete silinen;
    yiginSayisi--;
}

// Peek tepedeki kaydi O(1) zamanda okur ve yiginin baglantilarini korur.
static void yiginPeek()
{
    if (top == nullptr) {
        cout << "[!] Islem gecmisi yigini bos. Gosterilecek kayit yok.\n";
        return;
    }

    cout << "[OK] En son yapilan islem: " << top->aciklama << "\n";
}

static void yiginListele()
{
    if (top == nullptr) {
        cout << "[!] Islem gecmisi yigini bos.\n";
        return;
    }

    baslikYazdir("ISLEM GECMISI (LIFO)");
    // Gecici bir isaretciyle tepeden asagi gideriz. Boylece top degismez.
    int sira = 1;
    for (const IslemDugumu* dugum = top; dugum != nullptr; dugum = dugum->next) {
        cout << "  " << sira << ". " << dugum->aciklama << "\n";
        sira++;
    }
    cout << "Toplam islem: " << yiginSayisi << "\n";
}

static void yiginTemizle()
{
    // Her dugum bir kez silinir (O(n)). Silmeden once top bir sonraki dugume alinir.
    int silinenSayi = yiginSayisi;
    while (top != nullptr) {
        IslemDugumu* silinen = top;
        top = silinen->next;
        delete silinen;
    }
    yiginSayisi = 0;
    cout << "[OK] Islem gecmisi yigini: " << silinenSayi << " dugum silindi (delete).\n";
}

void islemKaydet(const string& aciklama)
{
    // Katalog menusu kitap ekleme ve silme islemlerinden sonra burayi cagirir.
    yiginPush(aciklama);
}

void modul2OrnekVeriYukle()
{
    islemKaydet("Ornek islem: Katalog listelendi.");
    islemKaydet("Ornek islem: Katalog analizi yapildi.");
}

void modul2Menu()
{
    while (true) {
        baslikYazdir("MODUL 2 - ODUNC SIRASI VE ISLEM GECMISI");
        cout << "  1. Odunc Sirasina Ogrenci Ekle (Queue - Enqueue)\n"
             << "  2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue - Dequeue)\n"
             << "  3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)\n"
             << "  4. Islem Gecmisi Yiginini Goruntule (Stack - LIFO)\n"
             << "  5. En Son Yapilan Islemi Gor (Stack - Peek)\n"
             << "  6. Son Islem Kaydini Yigindan Cikar (Stack - Pop)\n"
             << "  0. Ana Menuye Don\n";
        cizgiCiz();

        int secim = tamSayiOku("Seciminiz: ");
        switch (secim) {
            case 1:
            case 2:
            case 3:
                cout << "[!] Kuyruk sonraki adimda eklenecek.\n";
                break;
            case 4: yiginListele(); break;
            case 5: yiginPeek(); break;
            case 6: yiginPop(); break;
            case 0: return;
            default:
                cout << "[!] Gecersiz secim: " << secim << ". Lutfen 0-6 arasinda bir deger girin.\n";
        }
    }
}

void modul2Temizle()
{
    yiginTemizle();
}
