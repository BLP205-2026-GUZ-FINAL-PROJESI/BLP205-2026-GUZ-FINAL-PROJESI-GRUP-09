#include "modul2.h"
#include <iostream>
#include <limits>

using namespace std;

namespace {
    IslemDugum* stackTop = nullptr;
    OgrenciDugum* queueFront = nullptr;
    OgrenciDugum* queueRear = nullptr;
}

// --- STACK (LIFO) ISLEMLERI ---

bool islemYiginiBosMu() {
    return stackTop == nullptr;
}

void islemYigininaEkle(const string& aciklama) {
    IslemDugum* yeniDugum = new IslemDugum;
    yeniDugum->islemAciklama = aciklama;
    yeniDugum->next = stackTop;
    stackTop = yeniDugum;
}

// Ortak sozlesmeye gore diger modullerin de cagirabilecegi kopru fonksiyonu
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
        cout << "[Bilgi] Islem gecmisi yigini su an bos." << endl;
        return;
    }

    cout << "\n--- ISLEM GECMISI (STACK - LIFO) ---" << endl;
    IslemDugum* mevcut = stackTop;
    int sira = 1;
    while (mevcut != nullptr) {
        cout << sira << ". " << mevcut->islemAciklama << endl;
        mevcut = mevcut->next;
        sira++;
    }
    cout << "Toplam islem: " << (sira - 1) << endl;
}

// --- QUEUE (FIFO) ISLEMLERI ---

bool oduncKuyruguBosMu() {
    return queueFront == nullptr;
}

void oduncKuyrugunaEkle(const string& ogrenciNo, const string& adSoyad, const string& talepEdilenKitap) {
    OgrenciDugum* yeniDugum = new OgrenciDugum;
    yeniDugum->ogrenciNo = ogrenciNo;
    yeniDugum->adSoyad = adSoyad;
    yeniDugum->talepEdilenKitap = talepEdilenKitap;
    yeniDugum->next = nullptr;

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
    cikarilanOgrenci.next = nullptr;

    queueFront = queueFront->next;
    if (queueFront == nullptr) {
        queueRear = nullptr;
    }

    delete silinecek;
    return true;
}

void bekleyenKuyruguListele() {
    if (oduncKuyruguBosMu()) {
        cout << "[Bilgi] Odunc bekleme kuyrugunda su an ogrenci bulunmuyor." << endl;
        return;
    }

    cout << "\n--- ODUNC BEKLEME SIRASI (QUEUE - FIFO) ---" << endl;
    OgrenciDugum* mevcut = queueFront;
    int sira = 1;
    while (mevcut != nullptr) {
        cout << sira << ". Ogrenci No: " << mevcut->ogrenciNo
             << " | Ad Soyad: " << mevcut->adSoyad
             << " | Talep Edilen Kitap: " << mevcut->talepEdilenKitap << endl;
        mevcut = mevcut->next;
        sira++;
    }
    cout << "Toplam bekleyen ogrenci: " << (sira - 1) << endl;
}

// --- YARDIMCI, DEMO VE MENU FONKSIYONLARI ---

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
        cout << "[Hata] Lutfen gecerli bir tam sayi giriniz." << endl;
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
        cout << "[Hata] Bu alan bos birakilamaz." << endl;
    }
}

void modul2OrnekVeriYukle() {
    modul2BellekTemizle();

    oduncKuyrugunaEkle("2025101", "Erva Acar", "Deli");
    oduncKuyrugunaEkle("2025102", "Aras Demir", "Veri Yapilari ve Algoritmalar");
    oduncKuyrugunaEkle("2025103", "Tuana Kaya", "C++ Programlama");

    islemYigininaEkle("Ornek odunc sirasi kaydi eklendi: 2025101 - Erva Acar");
    islemYigininaEkle("Ornek odunc sirasi kaydi eklendi: 2025102 - Aras Demir");
    islemYigininaEkle("Ornek odunc sirasi kaydi eklendi: 2025103 - Tuana Kaya");

    cout << "[OK] Modul 2 icin ornek kuyruk ve islem gecmisi verileri yuklendi." << endl;
}

void modul2DemoCalistir() {
    cout << "\n=== MODUL 2 HIZLI DEMO (STACK & QUEUE) ===" << endl;
    modul2OrnekVeriYukle();
    bekleyenKuyruguListele();
    islemGecmisiniListele();

    string sonIslem;
    if (sonIslemiGor(sonIslem)) {
        cout << "[Peek] En ustteki islem: " << sonIslem << endl;
    }

    OgrenciDugum hizmetAlan;
    if (siradakiOgrenciyiCikar(hizmetAlan)) {
        cout << "[Dequeue] Siradaki ogrenciye kitap verildi: "
             << hizmetAlan.ogrenciNo << " - " << hizmetAlan.adSoyad
             << " (" << hizmetAlan.talepEdilenKitap << ")" << endl;
        islemYigininaEkle("Odunc verildi (Dequeue): " + hizmetAlan.ogrenciNo + " - " + hizmetAlan.talepEdilenKitap);
    }

    string geriAlinanIslem;
    if (islemYiginindanCikar(geriAlinanIslem)) {
        cout << "[Pop/Undo] Yigindan cikarilan islem: " << geriAlinanIslem << endl;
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
        cout << "\n--MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE)--" << endl;
        cout << "1. Odunc Sirasina Ogrenci Ekle (Queue Enqueue)" << endl;
        cout << "2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue Dequeue)" << endl;
        cout << "3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)" << endl;
        cout << "4. Islem Gecmisi Yiginini Goruntule (Stack LIFO)" << endl;
        cout << "5. En Son Yapilan Islemi Gor (Stack Peek/Top)" << endl;
        cout << "6. Son Islemi Geri Al / Yigindan Cikar (Stack Pop/Undo)" << endl;
        cout << "0. Ana Menuye Don" << endl;

        secim = tamSayiOku("Alt Seciminiz: ");

        switch (secim) {
            case 1: {
                string ogrenciNo = satirOku("Ogrenci No: ");
                string adSoyad = satirOku("Ad Soyad: ");
                string kitapAdi = satirOku("Talep Edilen Kitap: ");
                oduncKuyrugunaEkle(ogrenciNo, adSoyad, kitapAdi);
                string kayitMesaji = "Kuyruga eklendi: " + ogrenciNo + " - " + adSoyad + " (" + kitapAdi + ")";
                islemYigininaEkle(kayitMesaji);
                cout << "[OK] Ogrenci odunc bekleme sirasina eklendi." << endl;
                break;
            }
            case 2: {
                OgrenciDugum cikarilan;
                if (siradakiOgrenciyiCikar(cikarilan)) {
                    cout << "[OK] Kitap teslim edildi ve ogrenci kuyruktan cikarildi: "
                         << cikarilan.ogrenciNo << " - " << cikarilan.adSoyad
                         << " | Kitap: " << cikarilan.talepEdilenKitap << endl;
                    islemYigininaEkle("Odunc verildi (Dequeue): " + cikarilan.ogrenciNo + " - " + cikarilan.talepEdilenKitap);
                } else {
                    cout << "[Uyari] Bekleyen ogrenci kuyrugu bos, islem yapilamadi." << endl;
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
                    cout << "[Stack Top/Peek] En son islem: " << enUstIslem << endl;
                } else {
                    cout << "[Uyari] Islem gecmisi yigini bos." << endl;
                }
                break;
            }
            case 6: {
                string geriAlinan;
                if (islemYiginindanCikar(geriAlinan)) {
                    cout << "[OK] Yigindan cikarilan (geri alinan) islem: " << geriAlinan << endl;
                } else {
                    cout << "[Uyari] Geri alinacak islem yok, yigin bos." << endl;
                }
                break;
            }
            case 0:
                cout << "[Bilgi] Ana menuye donuluyor..." << endl;
                break;
            default:
                cout << "[Hata] Gecersiz secim yaptiniz. Lutfen 0-6 arasinda bir deger girin." << endl;
                break;
        }
    } while (secim != 0);
}