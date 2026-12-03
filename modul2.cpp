#include "modul2.h"
#include <iostream>
#include <limits>

using namespace std;

// Modül 2 için yığın (Stack) ve kuyruk (Queue) başlangıç işaretçileri
static IslemDugum* stackTop = NULL;
static OgrenciDugum* queueFront = NULL;
static OgrenciDugum* queueRear = NULL;

// --- STACK (LIFO) İŞLEMLERİ ---

bool islemYiginiBosMu() {
    return (stackTop == NULL);
}

void islemYigininaEkle(const string& aciklama) {
    IslemDugum* yeniDugum = new IslemDugum;
    yeniDugum->islemAciklama = aciklama;
    yeniDugum->next = stackTop;
    stackTop = yeniDugum;
}

// Diğer modüllerin de işlem kaydı düşebilmesi için köprü fonksiyon
void islemGecmisineEkle(string aciklama) {
    islemYigininaEkle(aciklama);
}

bool islemYiginindanCikar(string& cikarilanAciklama) {
    if (islemYiginiBosMu()) {
        return false;
    }

    IslemDugum* silinecek = stackTop;
    cikarilanAciklama = silinecek->islemAciklama;
    stackTop = stackTop->next;
    delete silinecek;
    return true;
}

bool sonIslemiGor(string& enUstAciklama) {
    if (islemYiginiBosMu()) {
        return false;
    }

    enUstAciklama = stackTop->islemAciklama;
    return true;
}

void islemGecmisiniListele() {
    if (islemYiginiBosMu()) {
        cout << "Islem gecmisi yigini su an bos.\n";
        return;
    }

    cout << "\n--- ISLEM GECMISI (STACK - LIFO) ---\n";
    IslemDugum* gecici = stackTop;
    int sira = 1;

    while (gecici != NULL) {
        cout << sira << ". " << gecici->islemAciklama << "\n";
        gecici = gecici->next;
        sira++;
    }

    cout << "Toplam islem: " << (sira - 1) << "\n";
}

// --- QUEUE (FIFO) İŞLEMLERİ ---

bool oduncKuyruguBosMu() {
    return (queueFront == NULL);
}

void oduncKuyrugunaEkle(const string& ogrenciNo, const string& adSoyad, const string& talepEdilenKitap) {
    OgrenciDugum* yeniDugum = new OgrenciDugum;
    yeniDugum->ogrenciNo = ogrenciNo;
    yeniDugum->adSoyad = adSoyad;
    yeniDugum->talepEdilenKitap = talepEdilenKitap;
    yeniDugum->next = NULL;

    if (oduncKuyruguBosMu()) {
        queueFront = yeniDugum;
        queueRear = yeniDugum;
    } else {
        queueRear->next = yeniDugum;
        queueRear = yeniDugum;
    }
}

bool siradakiOgrenciyiCikar(OgrenciDugum& cikarilanOgrenci) {
    if (oduncKuyruguBosMu()) {
        return false;
    }

    OgrenciDugum* silinecek = queueFront;
    cikarilanOgrenci.ogrenciNo = silinecek->ogrenciNo;
    cikarilanOgrenci.adSoyad = silinecek->adSoyad;
    cikarilanOgrenci.talepEdilenKitap = silinecek->talepEdilenKitap;
    cikarilanOgrenci.next = NULL;

    queueFront = queueFront->next;
    if (queueFront == NULL) {
        queueRear = NULL;
    }

    delete silinecek;
    return true;
}

void bekleyenKuyruguListele() {
    if (oduncKuyruguBosMu()) {
        cout << "Odunc bekleme kuyrugunda su an ogrenci bulunmuyor.\n";
        return;
    }

    cout << "\n--- ODUNC BEKLEME SIRASI (QUEUE - FIFO) ---\n";
    OgrenciDugum* gecici = queueFront;
    int sira = 1;

    while (gecici != NULL) {
        cout << sira << ". Ogrenci No: " << gecici->ogrenciNo
             << " | Ad Soyad: " << gecici->adSoyad
             << " | Talep Edilen Kitap: " << gecici->talepEdilenKitap << "\n";
        gecici = gecici->next;
        sira++;
    }

    cout << "Toplam bekleyen ogrenci: " << (sira - 1) << "\n";
}

// --- GİRİŞ YARDIMCILARI ---

int tamSayiOku(const string& mesaj) {
    int deger;

    while (true) {
        cout << mesaj;

        if (cin >> deger) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return deger;
        }

        if (cin.eof()) {
            return 0;
        }

        cout << "Hatali giris! Lutfen gecerli bir tam sayi girin.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string satirOku(const string& mesaj) {
    string girdi;

    while (true) {
        cout << mesaj;
        getline(cin, girdi);

        if (cin.eof() && girdi.empty()) {
            return "";
        }

        if (!girdi.empty()) {
            return girdi;
        }

        cout << "Bu alan bos birakilamaz. Lutfen tekrar girin.\n";
    }
}

// --- ÖRNEK VERİ, DEMO, BELLEK TEMİZLİĞİ VE MENÜ ---

void modul2OrnekVeriYukle() {
    modul2BellekTemizle();

    oduncKuyrugunaEkle("2025101", "Erva Acar", "Deli");
    oduncKuyrugunaEkle("2025102", "Aras Demir", "Veri Yapilari ve Algoritmalar");
    oduncKuyrugunaEkle("2025103", "Tuana Kaya", "C++ Programlama");

    islemYigininaEkle("Ornek odunc sirasi kaydi eklendi: 2025101 - Erva Acar");
    islemYigininaEkle("Ornek odunc sirasi kaydi eklendi: 2025102 - Aras Demir");
    islemYigininaEkle("Ornek odunc sirasi kaydi eklendi: 2025103 - Tuana Kaya");

    cout << "Modul 2 icin ornek veriler yuklendi.\n";
}

void modul2DemoCalistir() {
    cout << "\n=== MODUL 2 HIZLI DEMO (STACK & QUEUE) ===\n";
    modul2OrnekVeriYukle();
    bekleyenKuyruguListele();
    islemGecmisiniListele();

    string sonIslem;
    if (sonIslemiGor(sonIslem)) {
        cout << "En ustteki islem: " << sonIslem << "\n";
    }

    OgrenciDugum hizmetAlan;
    if (siradakiOgrenciyiCikar(hizmetAlan)) {
        cout << "Siradaki ogrenciye kitap verildi: "
             << hizmetAlan.ogrenciNo << " - " << hizmetAlan.adSoyad
             << " (" << hizmetAlan.talepEdilenKitap << ")\n";
        islemYigininaEkle("Odunc verildi: " + hizmetAlan.ogrenciNo + " - " + hizmetAlan.talepEdilenKitap);
    }

    string geriAlinanIslem;
    if (islemYiginindanCikar(geriAlinanIslem)) {
        cout << "Yigindan cikarilan islem: " << geriAlinanIslem << "\n";
    }

    bekleyenKuyruguListele();
    islemGecmisiniListele();
}

void modul2BellekTemizle() {
    string geciciIslem;
    while (islemYiginindanCikar(geciciIslem)) {
    }

    OgrenciDugum geciciOgrenci;
    while (siradakiOgrenciyiCikar(geciciOgrenci)) {
    }
}

void modul2Menu() {
    int secim = -1;

    do {
        cout << "\n--MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE)--\n";
        cout << "1. Odunc Sirasina Ogrenci Ekle (Queue Enqueue)\n";
        cout << "2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue Dequeue)\n";
        cout << "3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)\n";
        cout << "4. Islem Gecmisi Yiginini Goruntule (Stack LIFO)\n";
        cout << "5. En Son Yapilan Islemi Gor (Stack Peek/Top)\n";
        cout << "6. Son Islemi Geri Al / Yigindan Cikar (Stack Pop/Undo)\n";
        cout << "0. Ana Menuye Don\n";

        secim = tamSayiOku("Alt Seciminiz: ");

        switch (secim) {
            case 1: {
                string ogrenciNo = satirOku("Ogrenci No: ");
                string adSoyad = satirOku("Ad Soyad: ");
                string kitapAdi = satirOku("Talep Edilen Kitap: ");

                oduncKuyrugunaEkle(ogrenciNo, adSoyad, kitapAdi);
                islemYigininaEkle("Kuyruga eklendi: " + ogrenciNo + " - " + adSoyad + " (" + kitapAdi + ")");
                cout << "Ogrenci odunc bekleme sirasina eklendi.\n";
                break;
            }
            case 2: {
                OgrenciDugum cikarilan;
                if (siradakiOgrenciyiCikar(cikarilan)) {
                    cout << "Kitap teslim edildi ve ogrenci kuyruktan cikarildi: "
                         << cikarilan.ogrenciNo << " - " << cikarilan.adSoyad
                         << " | Kitap: " << cikarilan.talepEdilenKitap << "\n";
                    islemYigininaEkle("Odunc verildi: " + cikarilan.ogrenciNo + " - " + cikarilan.talepEdilenKitap);
                } else {
                    cout << "Bekleyen ogrenci kuyrugu bos, islem yapilamadi.\n";
                }
                break;
            }
            case 3:
                bekleyenKuyruguListele();
                break;
            case 4:
                islemGecmisiniListele();
                break;
            case 5: {
                string enUstIslem;
                if (sonIslemiGor(enUstIslem)) {
                    cout << "En son islem: " << enUstIslem << "\n";
                } else {
                    cout << "Islem gecmisi yigini bos.\n";
                }
                break;
            }
            case 6: {
                string geriAlinan;
                if (islemYiginindanCikar(geriAlinan)) {
                    cout << "Yigindan cikarilan islem: " << geriAlinan << "\n";
                } else {
                    cout << "Geri alinacak islem yok, yigin bos.\n";
                }
                break;
            }
            case 0:
                cout << "Ana menuye donuluyor...\n";
                break;
            default:
                cout << "Gecersiz secim yaptiniz. Lutfen 0-6 arasinda bir deger girin.\n";
                break;
        }
    } while (secim != 0);
}