// ============================================================================
//  modul2_yigin_kuyruk.cpp
//  Modul 2: Yigin (islem gecmisi) ve kuyruk (odunc bekleme sirasi)
//  Sorumlu: 3. Ogrenci
//
//  Iki veri yapisini de STL kullanmadan bagli liste ile kendimiz yazdik:
//    - Yigin (Stack, LIFO): son yapilan islem ilk cikar. Islem gecmisi icin.
//    - Kuyruk (Queue, FIFO): ilk gelen ogrenci ilk alir. Odunc bekleme sirasi.
//
//  Islemler ve zaman karmasikliklari (n = o yapidaki dugum sayisi):
//    Yigin push / pop / peek ...... O(1)  (hep tepeden islem)
//    Kuyruk enqueue / dequeue ..... O(1)  (front ve rear isaretcileri sayesinde)
//    Yiginda/kuyrukta tekrar kontrol
//    ve listeleme ................. O(n)  (tum dugumleri gezer)
// ============================================================================
#include "modul2_yigin_kuyruk.h"
#include "ortak.h"

#include <iostream>

using namespace std;

// Yigin dugumu: bir islem kaydini ve kendinden onceki kayda baglantiyi tutar.
struct IslemDugumu {
    string aciklama;     // Islemin metni (ornek: "Kitap eklendi: ...")
    IslemDugumu* next;   // Gecmisteki bir onceki islem
};

// Top her zaman en yeni kaydi gosterir. Bos yiginda top nullptr olur.
static IslemDugumu* top = nullptr;
static int yiginSayisi = 0;

// Kuyruk dugumu: bekleyen bir ogrencinin bilgisini ve siradaki sonraki
// ogrenciye baglantiyi tutar.
struct OgrenciDugumu {
    int ogrenciNo;        // Ogrenci numarasi (tekrar kontrolunde anahtar)
    string adSoyad;       // Ogrencinin adi soyadi
    string istenenKitap;  // Bekledigi kitabin adi
    OgrenciDugumu* next;  // Siradaki bir sonraki ogrenci
};

// Front siradaki ogrenciyi, rear ise en son eklenen ogrenciyi gosterir.
// Bos kuyrukta ikisi de nullptr, dolu kuyrukta rear->next nullptr'dir.
static OgrenciDugumu* front = nullptr;
static OgrenciDugumu* rear = nullptr;
static int kuyrukSayisi = 0;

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
    // Gecici isaretciyle tepeden asagi her kaydi bir kez okuruz (O(n)).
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

// Tekrar kontrolu mevcut kuyrukta yapilir (O(n)). Kitabini alip siradan
// cikan bir ogrenci daha sonra yeniden kuyruga girebilir.
static bool kuyruktaOgrenciVar(int ogrenciNo)
{
    for (const OgrenciDugumu* dugum = front; dugum != nullptr; dugum = dugum->next) {
        if (dugum->ogrenciNo == ogrenciNo) {
            return true;
        }
    }
    return false;
}

// Rear'i tuttugumuz icin gecerli bir kaydi kuyrugun sonuna baglamak O(1).
static void kuyrugaEkle(int ogrenciNo, const string& adSoyad, const string& istenenKitap)
{
    OgrenciDugumu* dugum = new OgrenciDugumu{ogrenciNo, adSoyad, istenenKitap, nullptr};
    if (rear == nullptr) {
        front = dugum;       // Bos kuyruktaki ilk dugum iki ucu da olusturur.
    } else {
        rear->next = dugum;  // Eski son dugum artik yeni dugume bagli.
    }
    rear = dugum;
    kuyrukSayisi++;
}

static void kuyruktanCikar()
{
    if (front == nullptr) {
        cout << "[!] Odunc kuyrugu bos. Sirada ogrenci yok.\n";
        return;
    }

    OgrenciDugumu* siradaki = front;
    // Ekran ve yigin ayni teslim bilgisini kullanir. Metni, ogrencinin
    // dugumu hala bellekteyken hazirlayip gecmise ekleriz.
    const string aciklama = "Kitap verildi: \"" + siradaki->istenenKitap + "\" -> "
                          + siradaki->adSoyad + " (No: " + to_string(siradaki->ogrenciNo) + ")";
    islemKaydet(aciklama);

    // Ilk gelen ogrenci front'tadir. Bir sonraki dugumu basa almak O(1).
    front = siradaki->next;
    if (front == nullptr) {
        rear = nullptr;  // Son ogrenci cikinca rear da silinen dugumden ayrilir.
    }
    delete siradaki;
    kuyrukSayisi--;
    cout << "[OK] " << aciklama << ".\n";
}

static void kuyruguListele()
{
    if (front == nullptr) {
        cout << "[!] Odunc kuyrugu bos. Listelenecek ogrenci yok.\n";
        return;
    }

    baslikYazdir("ODUNC BEKLEME SIRASI (FIFO)");
    // Front'tan basladigimiz icin en uzun suredir bekleyen ogrenci once yazilir.
    int sira = 1;
    for (const OgrenciDugumu* dugum = front; dugum != nullptr; dugum = dugum->next) {
        cout << "  " << sira << ". " << dugum->ogrenciNo << " - " << dugum->adSoyad
             << " | Kitap: " << dugum->istenenKitap << "\n";
        sira++;
    }
    cout << "Toplam bekleyen ogrenci: " << kuyrukSayisi << "\n";
}

static void kuyrukTemizle()
{
    int silinenSayi = kuyrukSayisi;
    // Temizlikte teslim islemi yapilmaz. Her dugumun next'ini alip o dugumu sileriz.
    while (front != nullptr) {
        OgrenciDugumu* silinen = front;
        front = silinen->next;
        delete silinen;
    }
    rear = nullptr;
    kuyrukSayisi = 0;
    cout << "[OK] Odunc kuyrugu: " << silinenSayi << " dugum silindi (delete).\n";
}

static void menuKuyrugaEkle()
{
    baslikYazdir("ODUNC SIRASINA OGRENCI EKLE");
    int ogrenciNo = tamSayiOku("Ogrenci no: ");
    if (ogrenciNo <= 0) {
        cout << "[!] Ogrenci no pozitif olmali.\n";
        return;
    }
    if (kuyruktaOgrenciVar(ogrenciNo)) {
        cout << "[!] " << ogrenciNo << " numarali ogrenci zaten kuyrukta.\n";
        return;
    }

    // Numara gecerliyse kalan bilgileri alir, sonra dugumu olustururuz.
    string adSoyad = metinOku("Ad soyad: ");
    string istenenKitap = metinOku("Istenen kitap: ");
    kuyrugaEkle(ogrenciNo, adSoyad, istenenKitap);
    cout << "[+] " << adSoyad << " odunc sirasina eklendi. Sira no: " << kuyrukSayisi << "\n";
}

void islemKaydet(const string& aciklama)
{
    // Katalog menusu kitap ekleme ve silme islemlerinden sonra burayi cagirir.
    yiginPush(aciklama);
}

// Acilista (main icinden) bir kez cagrilir: yigina iki ornek islem iter ve
// kuyruga uc ornek ogrenci ekler. Boylece menu bos veriyle acilmaz.
void modul2OrnekVeriYukle()
{
    islemKaydet("Ornek islem: Katalog listelendi.");
    islemKaydet("Ornek islem: Katalog analizi yapildi.");
    kuyrugaEkle(1001, "Deniz Kaya", "Kucuk Prens");
    kuyrugaEkle(1002, "Ece Aydin", "Seker Portakali");
    kuyrugaEkle(1003, "Mert Arslan", "Kurk Mantolu Madonna");
}

// Modul 2 ana menusu. Kuyruk islemleri (1-3) ve yigin islemleri (4-6) buradan
// cagrilir. Kullanici 0 secene kadar doner.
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
            case 1: menuKuyrugaEkle(); break;
            case 2: kuyruktanCikar(); break;
            case 3: kuyruguListele(); break;
            case 4: yiginListele(); break;
            case 5: yiginPeek(); break;
            case 6: yiginPop(); break;
            case 0: return;
            default:
                cout << "[!] Gecersiz secim: " << secim << ". Lutfen 0-6 arasinda bir deger girin.\n";
        }
    }
}

// Cikista (main icinden) cagrilir: hem yigini hem kuyrugu bosaltir ki
// new ile ayrilan tum dugumler delete edilsin (bellek sizmasi olmasin).
void modul2Temizle()
{
    yiginTemizle();
    kuyrukTemizle();
}
