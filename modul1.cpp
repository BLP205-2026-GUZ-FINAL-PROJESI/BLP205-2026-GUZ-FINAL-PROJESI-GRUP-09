#include "modul1.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>

using namespace std;

// MODUL 1 GLOBAL LISTE BASLARI
static KitapDugum* kitapBas = NULL;
static DuyuruDugum* duyuruBas = NULL;

// GIRIS KONTROLU
static int tamSayiOku(string mesaj) {
    int deger;

    while (true) {
        cout << mesaj;

        if (cin >> deger) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return deger;
        }

        cout << "Hatali giris! Lutfen sayi girin.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// KITAP ID KONTROLU
static bool kitapIdVarMi(int id) {
    KitapDugum* gecici = kitapBas;

    while (gecici != NULL) {
        if (gecici->kitapId == id) {
            return true;
        }
        gecici = gecici->next;
    }

    return false;
}

// YENI KITAP DUGUMU OLUSTURMA
static KitapDugum* yeniKitapOlustur(
    int id, string ad, string yazar, int sayfa) {

    KitapDugum* yeni = new KitapDugum;

    yeni->kitapId = id;
    yeni->kitapAdi = ad;
    yeni->yazarAdi = yazar;
    yeni->sayfaSayisi = sayfa;
    yeni->next = NULL;
    yeni->prev = NULL;

    return yeni;
}

// KITABI LISTENIN BASINA EKLEME
void kitapEkleBasa(int id, string ad, string yazar, int sayfa) {

    if (id <= 0 || sayfa <= 0 || kitapIdVarMi(id)) {
        cout << "Kitap eklenemedi. ID veya sayfa sayisini kontrol edin.\n";
        return;
    }

    KitapDugum* yeni = yeniKitapOlustur(id, ad, yazar, sayfa);

    if (kitapBas == NULL) {
        kitapBas = yeni;
    }
    else {
        yeni->next = kitapBas;
        kitapBas->prev = yeni;
        kitapBas = yeni;
    }

    cout << "Kitap listenin basina eklendi.\n";
    islemGecmisineEkle("Kitap liste basina eklendi");
}

// KITABI LISTENIN SONUNA EKLEME
void kitapEkleSona(int id, string ad, string yazar, int sayfa) {

    if (id <= 0 || sayfa <= 0 || kitapIdVarMi(id)) {
        cout << "Kitap eklenemedi. ID veya sayfa sayisini kontrol edin.\n";
        return;
    }

    KitapDugum* yeni = yeniKitapOlustur(id, ad, yazar, sayfa);

    if (kitapBas == NULL) {
        kitapBas = yeni;
    }
    else {
        KitapDugum* gecici = kitapBas;

        while (gecici->next != NULL) {
            gecici = gecici->next;
        }

        gecici->next = yeni;
        yeni->prev = gecici;
    }

    cout << "Kitap listenin sonuna eklendi.\n";
    islemGecmisineEkle("Kitap liste sonuna eklendi");
}

// BELIRLI BIR KITAPTAN ONCE EKLEME
bool kitapEkleOncesine(
    int hedefId, int id, string ad, string yazar, int sayfa) {

    if (id <= 0 || sayfa <= 0 || kitapIdVarMi(id)) {
        cout << "Kitap eklenemedi. ID veya sayfa sayisini kontrol edin.\n";
        return false;
    }

    KitapDugum* hedef = kitapBas;

    while (hedef != NULL && hedef->kitapId != hedefId) {
        hedef = hedef->next;
    }

    if (hedef == NULL) {
        cout << "Hedef kitap bulunamadi.\n";
        return false;
    }

    KitapDugum* yeni = yeniKitapOlustur(id, ad, yazar, sayfa);

    yeni->next = hedef;
    yeni->prev = hedef->prev;

    if (hedef->prev != NULL) {
        hedef->prev->next = yeni;
    }
    else {
        kitapBas = yeni;
    }

    hedef->prev = yeni;

    cout << "Kitap hedef kitaptan once eklendi.\n";
    islemGecmisineEkle("Hedef kitaptan once kitap eklendi");

    return true;
}

// ID ILE KITAP SILME
bool kitapSil(int id) {

    KitapDugum* silinecek = kitapBas;

    while (silinecek != NULL && silinecek->kitapId != id) {
        silinecek = silinecek->next;
    }

    if (silinecek == NULL) {
        cout << "Silinecek kitap bulunamadi.\n";
        return false;
    }

    if (silinecek->prev != NULL) {
        silinecek->prev->next = silinecek->next;
    }
    else {
        kitapBas = silinecek->next;
    }

    if (silinecek->next != NULL) {
        silinecek->next->prev = silinecek->prev;
    }

    delete silinecek;

    cout << "Kitap basariyla silindi.\n";
    islemGecmisineEkle("Kitap silindi");

    return true;
}

// LISTEYI ILERI DOGRU YAZDIRMA
void kitaplariIleriListele() {

    if (kitapBas == NULL) {
        cout << "Kitap listesi bos.\n";
        return;
    }

    KitapDugum* gecici = kitapBas;

    cout << "\n--- KITAP LISTESI (ILERI) ---\n";

    while (gecici != NULL) {
        cout << "ID: " << gecici->kitapId
             << " | Kitap: " << gecici->kitapAdi
             << " | Yazar: " << gecici->yazarAdi
             << " | Sayfa: " << gecici->sayfaSayisi << "\n";

        gecici = gecici->next;
    }
}

// LISTEYI GERI DOGRU YAZDIRMA
void kitaplariGeriListele() {

    if (kitapBas == NULL) {
        cout << "Kitap listesi bos.\n";
        return;
    }

    KitapDugum* gecici = kitapBas;

    while (gecici->next != NULL) {
        gecici = gecici->next;
    }

    cout << "\n--- KITAP LISTESI (GERI) ---\n";

    while (gecici != NULL) {
        cout << "ID: " << gecici->kitapId
             << " | Kitap: " << gecici->kitapAdi
             << " | Yazar: " << gecici->yazarAdi
             << " | Sayfa: " << gecici->sayfaSayisi << "\n";

        gecici = gecici->prev;
    }
}

// KATALOG ISTATISTIKLERI
void katalogIstatistikleri() {

    if (kitapBas == NULL) {
        cout << "Liste bos. Istatistik hesaplanamiyor.\n";
        return;
    }

    int toplamKitap = 0;
    int toplamSayfa = 0;

    KitapDugum* enAz = kitapBas;
    KitapDugum* enFazla = kitapBas;
    KitapDugum* gecici = kitapBas;

    while (gecici != NULL) {

        toplamKitap++;
        toplamSayfa += gecici->sayfaSayisi;

        if (gecici->sayfaSayisi < enAz->sayfaSayisi) {
            enAz = gecici;
        }

        if (gecici->sayfaSayisi > enFazla->sayfaSayisi) {
            enFazla = gecici;
        }

        gecici = gecici->next;
    }

    cout << "\n--- KATALOG ISTATISTIKLERI ---\n";
    cout << "Toplam kitap sayisi: " << toplamKitap << "\n";
    cout << "Toplam sayfa sayisi: " << toplamSayfa << "\n";
    cout << "Ortalama sayfa sayisi: "
         << (double)toplamSayfa / toplamKitap << "\n";

    cout << "En az sayfali kitap: " << enAz->kitapAdi
         << " (" << enAz->sayfaSayisi << " sayfa)\n";

    cout << "En fazla sayfali kitap: " << enFazla->kitapAdi
         << " (" << enFazla->sayfaSayisi << " sayfa)\n";
}

// BELIRLI SAYFADAN FAZLA KITAPLARI LISTELEME
void belirliSayfadanFazlaKitaplariListele(int sinir) {

    KitapDugum* gecici = kitapBas;
    bool bulundu = false;

    cout << "\n--- " << sinir << " SAYFADAN FAZLA KITAPLAR ---\n";

    while (gecici != NULL) {

        if (gecici->sayfaSayisi > sinir) {
            cout << gecici->kitapAdi
                 << " - " << gecici->sayfaSayisi << " sayfa\n";
            bulundu = true;
        }

        gecici = gecici->next;
    }

    if (!bulundu) {
        cout << "Bu kosula uygun kitap bulunamadi.\n";
    }
}

// DAIRESEL DUYURU LISTESINE EKLEME
void duyuruEkle(int id, string metin) {

    DuyuruDugum* yeni = new DuyuruDugum;

    yeni->duyuruId = id;
    yeni->duyuruMetni = metin;
    yeni->next = NULL;

    if (duyuruBas == NULL) {
        duyuruBas = yeni;
        yeni->next = yeni;
    }
    else {
        DuyuruDugum* son = duyuruBas;

        while (son->next != duyuruBas) {
            son = son->next;
        }

        son->next = yeni;
        yeni->next = duyuruBas;
    }

    cout << "Duyuru eklendi.\n";
    islemGecmisineEkle("Yeni duyuru eklendi");
}

// DAIRESEL LISTEDE BIR TUR DUYURU GOSTERME
void duyurulariListele() {

    if (duyuruBas == NULL) {
        cout << "Duyuru listesi bos.\n";
        return;
    }

    DuyuruDugum* gecici = duyuruBas;

    cout << "\n--- DUYURULAR ---\n";

    do {
        cout << "Duyuru ID: " << gecici->duyuruId
             << " | " << gecici->duyuruMetni << "\n";

        gecici = gecici->next;

    } while (gecici != duyuruBas);
}

// KITAPLARI DOSYAYA KAYDETME
void kitaplariDosyayaKaydet() {

    ofstream dosya(KITAP_DOSYA_ADI.c_str());

    if (!dosya.is_open()) {
        cout << "Dosya kaydetmek icin acilamadi.\n";
        return;
    }

    KitapDugum* gecici = kitapBas;

    while (gecici != NULL) {
        dosya << gecici->kitapId << DOSYA_AYIRAC
              << gecici->kitapAdi << DOSYA_AYIRAC
              << gecici->yazarAdi << DOSYA_AYIRAC
              << gecici->sayfaSayisi << "\n";

        gecici = gecici->next;
    }

    dosya.close();

    cout << "Kitaplar dosyaya kaydedildi.\n";
    islemGecmisineEkle("Kitap katalogu dosyaya kaydedildi");
}

// KITAPLARI DOSYADAN OKUMA
void kitaplariDosyadanOku() {

    ifstream dosya(KITAP_DOSYA_ADI.c_str());

    if (!dosya.is_open()) {
        cout << "Kitap dosyasi bulunamadi veya acilamadi.\n";
        return;
    }

    // Eski listeyi temizle
    KitapDugum* gecici = kitapBas;

    while (gecici != NULL) {
        KitapDugum* silinecek = gecici;
        gecici = gecici->next;
        delete silinecek;
    }

    kitapBas = NULL;

    string satir;

    while (getline(dosya, satir)) {

        stringstream ss(satir);
        string idMetin, ad, yazar, sayfaMetin;

        if (!getline(ss, idMetin, DOSYA_AYIRAC)) continue;
        if (!getline(ss, ad, DOSYA_AYIRAC)) continue;
        if (!getline(ss, yazar, DOSYA_AYIRAC)) continue;
        if (!getline(ss, sayfaMetin)) continue;

        stringstream idAkis(idMetin);
        stringstream sayfaAkis(sayfaMetin);

        int id, sayfa;

        if (!(idAkis >> id) || !(sayfaAkis >> sayfa)) {
            continue;
        }

        if (id <= 0 || sayfa <= 0 || kitapIdVarMi(id)) {
            continue;
        }

        KitapDugum* yeni = yeniKitapOlustur(id, ad, yazar, sayfa);

        if (kitapBas == NULL) {
            kitapBas = yeni;
        }
        else {
            KitapDugum* son = kitapBas;

            while (son->next != NULL) {
                son = son->next;
            }

            son->next = yeni;
            yeni->prev = son;
        }
    }

    dosya.close();

    cout << "Kitaplar dosyadan okundu.\n";
    kitaplariIleriListele();

    islemGecmisineEkle("Kitap katalogu dosyadan okundu");
}

// ORNEK VERI YUKLEME
void modul1OrnekVeriYukle() {

    if (kitapBas == NULL) {
        kitapEkleSona(101, "Suc ve Ceza", "Dostoyevski", 687);
        kitapEkleSona(102, "Simyaci", "Paulo Coelho", 184);
        kitapEkleSona(103, "1984", "George Orwell", 352);
        kitapEkleSona(104, "Kurk Mantolu Madonna", "Sabahattin Ali", 160);
    }

    if (duyuruBas == NULL) {
        duyuruEkle(1, "Kutuphane hafta ici 09:00 - 18:00 aciktir.");
        duyuruEkle(2, "Kitap iade suresini kontrol etmeyi unutmayin.");
        duyuruEkle(3, "Yeni kitaplar katalog sistemine eklendi.");
    }

    cout << "Ornek veriler yuklendi.\n";
}

// MODUL DEMOSU
void modul1DemoCalistir() {

    modul1OrnekVeriYukle();

    kitaplariIleriListele();
    kitaplariGeriListele();
    katalogIstatistikleri();
    duyurulariListele();
}

// MODUL 1 BELLEK TEMIZLEME
void modul1BellekTemizle() {

    KitapDugum* kitapGecici = kitapBas;

    while (kitapGecici != NULL) {
        KitapDugum* silinecek = kitapGecici;
        kitapGecici = kitapGecici->next;
        delete silinecek;
    }

    kitapBas = NULL;

    if (duyuruBas != NULL) {

        DuyuruDugum* gecici = duyuruBas->next;

        while (gecici != duyuruBas) {
            DuyuruDugum* silinecek = gecici;
            gecici = gecici->next;
            delete silinecek;
        }

        delete duyuruBas;
        duyuruBas = NULL;
    }
}

// MODUL 3 ICIN KITAP LISTESININ BASINI DONDURME
KitapDugum* kitapListesiBasGetir() {
    return kitapBas;
}

// MODUL 1 MENUSU
void modul1Menu() {

    int secim;

    do {
        cout << "\n========== MODUL 1: KITAP YONETIMI ==========\n";
        cout << "1. Kitap ekle (basa)\n";
        cout << "2. Kitap ekle (sona)\n";
        cout << "3. Belirli kitaptan once ekle\n";
        cout << "4. Kitap sil\n";
        cout << "5. Kitaplari ileri listele\n";
        cout << "6. Kitaplari geri listele\n";
        cout << "7. Katalog istatistikleri\n";
        cout << "8. Belirli sayfadan fazla kitaplari listele\n";
        cout << "9. Duyuru ekle\n";
        cout << "10. Duyurulari listele\n";
        cout << "11. Kitaplari dosyaya kaydet\n";
        cout << "12. Kitaplari dosyadan oku\n";
        cout << "13. Ornek verileri yukle\n";
        cout << "0. Ana menuye don\n";

        secim = tamSayiOku("Seciminiz: ");

        int id, hedefId, sayfa, sinir;
        string ad, yazar, metin;

        switch (secim) {

            case 1:
                id = tamSayiOku("Kitap ID: ");
                cout << "Kitap adi: ";
                getline(cin, ad);
                cout << "Yazar adi: ";
                getline(cin, yazar);
                sayfa = tamSayiOku("Sayfa sayisi: ");
                kitapEkleBasa(id, ad, yazar, sayfa);
                break;

            case 2:
                id = tamSayiOku("Kitap ID: ");
                cout << "Kitap adi: ";
                getline(cin, ad);
                cout << "Yazar adi: ";
                getline(cin, yazar);
                sayfa = tamSayiOku("Sayfa sayisi: ");
                kitapEkleSona(id, ad, yazar, sayfa);
                break;

            case 3:
                hedefId = tamSayiOku("Once eklenecek hedef kitabin ID'si: ");
                id = tamSayiOku("Yeni kitap ID: ");
                cout << "Kitap adi: ";
                getline(cin, ad);
                cout << "Yazar adi: ";
                getline(cin, yazar);
                sayfa = tamSayiOku("Sayfa sayisi: ");
                kitapEkleOncesine(hedefId, id, ad, yazar, sayfa);
                break;

            case 4:
                id = tamSayiOku("Silinecek kitap ID: ");
                kitapSil(id);
                break;

            case 5:
                kitaplariIleriListele();
                break;

            case 6:
                kitaplariGeriListele();
                break;

            case 7:
                katalogIstatistikleri();
                break;

            case 8:
                sinir = tamSayiOku("Sayfa siniri: ");
                belirliSayfadanFazlaKitaplariListele(sinir);
                break;

            case 9:
                id = tamSayiOku("Duyuru ID: ");
                cout << "Duyuru metni: ";
                getline(cin, metin);
                duyuruEkle(id, metin);
                break;

            case 10:
                duyurulariListele();
                break;

            case 11:
                kitaplariDosyayaKaydet();
                break;

            case 12:
                kitaplariDosyadanOku();
                break;

            case 13:
                modul1OrnekVeriYukle();
                break;

            case 0:
                cout << "Ana menuye donuluyor.\n";
                break;

            default:
                cout << "Gecersiz secim. Tekrar deneyin.\n";
        }

    } while (secim != 0);
}
