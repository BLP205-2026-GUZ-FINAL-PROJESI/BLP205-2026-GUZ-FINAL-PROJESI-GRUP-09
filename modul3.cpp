#include <iostream> //cout ve cin icin
#include <iomanip> //setw left icin
#include <limits>
#include "modul3.h" // kendi dosyamizdakileri tanimak icin

using namespace std;

// Bagli listedeki dugumleri hizli indeks erisimi icin dinamik diziye kopyalar
KitapDugum* listedenDiziyeAktar(KitapDugum* head, int& boyut) { //bagli listeden diziye aktarim
    boyut = 0;
    KitapDugum* temp = head;
    while (temp != nullptr) { //listede kac kitap oldugunu say
        boyut++;
        temp = temp->next;
    }

    if (boyut == 0) {  //liste bossa bellek ayirma null don
        return nullptr;
    }

    KitapDugum* dizi = new KitapDugum[boyut];  //heap bellekte boyut kadar yer ayir
    temp = head;
    for (int i = 0; i < boyut; i++) {
        dizi[i] = *temp;  //dugumun tum verilerini kopyala
        dizi[i].next = nullptr;  //dizi elemanlarinin bagli liste isaretcilerini sifirla 
        dizi[i].prev = nullptr; //guvenlik
        temp = temp->next;
    }

    return dizi;  
}

//Sayfa sayisina gore kucukten buyuge siralar kabarcik siralama
SiralamaIstatistik bubbleSortSayfa(KitapDugum dizi[], int boyut) {
    SiralamaIstatistik istatistik = {0, 0};

    if (boyut <= 1 || dizi == nullptr) {
        return istatistik;
    }

    for (int i = 0; i < boyut - 1; i++) {
        bool takasOldu = false;
        for (int j = 0; j < boyut - i - 1; j++) { //i. eleman zaten sirali oldugu icin tekrar bakilmiyormus
            istatistik.karsilastirmaSayisi++;
            if (dizi[j].sayfaSayisi > dizi[j + 1].sayfaSayisi) {  //swap takas islemi
                KitapDugum gecici = dizi[j];
                dizi[j] = dizi[j + 1];
                dizi[j + 1] = gecici;
                istatistik.islemSayisi++;
                takasOldu = true;
            }
        }
        if (!takasOldu) { //hic takas olmadiysa dizi zaten siralidir devam etme
            break;
        }
    }

    return istatistik;
}

// insertion eklemeli siralama
SiralamaIstatistik insertionSortSayfa(KitapDugum dizi[], int boyut) {
    SiralamaIstatistik istatistik = {0, 0};

    if (boyut <= 1 || dizi == nullptr) {
        return istatistik;
    }

    for (int i = 1; i < boyut; i++) {
        KitapDugum anahtar = dizi[i];  //yerlestirilecek kitap
        int j = i - 1;

        while (j >= 0) {
            istatistik.karsilastirmaSayisi++;
            if (dizi[j].sayfaSayisi > anahtar.sayfaSayisi) {
                dizi[j + 1] = dizi[j];  //buyuk olani saga kaydir
                istatistik.islemSayisi++; // Kaydirma sayisi
                j--;
            } else {
                break;
            }
        }
        dizi[j + 1] = anahtar; //anahtari acılan bosluga yerlestir
    }

    return istatistik;
}

//quick hizli siralama, bol ve yonet
namespace { //icindeki fonksiyonlari bu dosyaya ozel private yapar
    int quickSortBolumle(KitapDugum dizi[], int sol, int sag, SiralamaIstatistik& istatistik) { // quick sort bolumleme partition yardimci fonksiyonu
        int pivotId = dizi[sag].kitapId; //en sondaki elemani pivot secer
        int i = sol - 1;

        for (int j = sol; j < sag; j++) {
            istatistik.karsilastirmaSayisi++;
            if (dizi[j].kitapId <= pivotId) { //esit veya kucuk eleman varsa i genisletilir
                i++;
                if (i != j) {
                    KitapDugum gecici = dizi[i];
                    dizi[i] = dizi[j]; //sol tarfla takas eder
                    dizi[j] = gecici;
                    istatistik.islemSayisi++; // Takas sayisi
                }
            }
        }

        if (i + 1 != sag) {
            KitapDugum gecici = dizi[i + 1];
            dizi[i + 1] = dizi[sag];
            dizi[sag] = gecici;
            istatistik.islemSayisi++;
        }

        return i + 1;
    }

    void quickSortOzyinelemeli(KitapDugum dizi[], int sol, int sag, SiralamaIstatistik& istatistik) { //pivotun sagında ve solunda kalanlari parcalara ayirip siralar
        if (sol < sag) {
            int pivotIndeks = quickSortBolumle(dizi, sol, sag, istatistik);
            quickSortOzyinelemeli(dizi, sol, pivotIndeks - 1, istatistik);
            quickSortOzyinelemeli(dizi, pivotIndeks + 1, sag, istatistik);
        }
    }
}

// kitap id sine gore kucukten buyuge siralar
SiralamaIstatistik quickSortId(KitapDugum dizi[], int sol, int sag) { //disariya acik ana fonksiyon
    SiralamaIstatistik istatistik = {0, 0};

    if (dizi == nullptr || sol >= sag || sol < 0) {
        return istatistik;
    }

    quickSortOzyinelemeli(dizi, sol, sag, istatistik);
    return istatistik;
}

//Kitap id sine gore sirali dizide ikili arama yapar
int binarySearchId(const KitapDugum dizi[], int boyut, int arananId, int& adimSayisi) { 
    adimSayisi = 0;

    if (dizi == nullptr || boyut <= 0) {
        return -1;
    }

    int sol = 0;
    int sag = boyut - 1;

    while (sol <= sag) {
        adimSayisi++;
        // (sol + sag) / 2 yerine bu formul kullanilirr. cok büyük sayilarda int tasmasini onler.
        int orta = sol + (sag - sol) / 2; //ortadaki elemana bakarak arama alanini her adimda yariya indirir

        if (dizi[orta].kitapId == arananId) {
            return orta;  //aranan kitap bulundu
        } else if (dizi[orta].kitapId < arananId) {
            sol = orta + 1; //aranan id daha buyuk sol yariyi tamamen ele
        } else {
            sag = orta - 1; //aranan id daha kucuk sag yariyi tamamen ele
        }
    }

    return -1; //dongu bittiyse kitap dizide yoktur
}

// Dizideki kitaplari tablo halinde ekrana yazdirir
void kitapDizisiYazdir(const KitapDugum dizi[], int boyut) {
    if (boyut == 0 || dizi == nullptr) {
        cout << "[!] Listelenecek kitap bulunamadi." << endl;
        return;
    }

    cout << "\n--------------------------------------------------------------------------" << endl;
    cout << left << setw(8) << "ID"  
         << setw(30) << "Kitap Adi"  // setw sutun genisligini karakter cinsinden sabitler
         << setw(25) << "Yazar Adi"
         << setw(10) << "Sayfa" << endl;
    cout << "--------------------------------------------------------------------------" << endl;

    for (int i = 0; i < boyut; i++) {
        cout << left << setw(8) << dizi[i].kitapId //left metinleri sola yaslar
             << setw(30) << dizi[i].kitapAdi
             << setw(25) << dizi[i].yazarAdi
             << setw(10) << dizi[i].sayfaSayisi << endl;
    }
    cout << "--------------------------------------------------------------------------" << endl;
}

// Modul 3 Hizli Demo Fonksiyonu Tum algoritmalari tek seferde test eder
void modul3DemoCalistir() {
    cout << "\n=== MODUL 3 HIZLI DEMO (SIRALAMA VE ARAMA) ===" << endl;
    KitapDugum* head = kitapListesiBasGetir();

    int boyut = 0;
    KitapDugum* dizi1 = listedenDiziyeAktar(head, boyut);
    if (dizi1 == nullptr || boyut == 0) {
        cout << "[!] Demo icin katalogda kitap bulunamadi." << endl;
        return;
    }

    SiralamaIstatistik bubbleSonuc = bubbleSortSayfa(dizi1, boyut);
    cout << "\n[1] Bubble Sort (Sayfa Sayisina Gore):";
    kitapDizisiYazdir(dizi1, boyut);
    cout << "    -> Karsilastirma: " << bubbleSonuc.karsilastirmaSayisi
         << " | Takas: " << bubbleSonuc.islemSayisi << endl;
    delete[] dizi1;

    KitapDugum* dizi2 = listedenDiziyeAktar(head, boyut);
    SiralamaIstatistik insertionSonuc = insertionSortSayfa(dizi2, boyut);
    cout << "\n[2] Insertion Sort (Sayfa Sayisina Gore):";
    kitapDizisiYazdir(dizi2, boyut);
    cout << "    -> Karsilastirma: " << insertionSonuc.karsilastirmaSayisi
         << " | Kaydirma: " << insertionSonuc.islemSayisi << endl;
    delete[] dizi2;

    KitapDugum* dizi3 = listedenDiziyeAktar(head, boyut);
    SiralamaIstatistik quickSonuc = quickSortId(dizi3, 0, boyut - 1);
    cout << "\n[3] Quick Sort (Kitap ID'sine Gore):";
    kitapDizisiYazdir(dizi3, boyut);
    cout << "    -> Karsilastirma: " << quickSonuc.karsilastirmaSayisi
         << " | Takas: " << quickSonuc.islemSayisi << endl;

    int hedefId = dizi3[boyut / 2].kitapId;
    int adim = 0;
    int indeks = binarySearchId(dizi3, boyut, hedefId, adim);
    cout << "\n[4] Binary Search (Ornek ID: " << hedefId << "):" << endl;
    if (indeks != -1) {
        cout << "    -> Bulundu! Indeks: " << indeks
             << " | Kitap: " << dizi3[indeks].kitapAdi
             << " | Adim Sayisi: " << adim << endl;
    }
    delete[] dizi3;

    islemGecmisineEkle("Modul 3 demo: Tum siralama ve arama algoritmalari calistirildi");
}

// Modul 3 Etkilesimli Alt Menu
void modul3Menu() {
    int secim = -1;
    do {
        cout << "\n[MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI]" << endl;
        cout << "1. Bubble Sort (Sayfa Sayisina Gore Sirala)" << endl;
        cout << "2. Insertion Sort (Sayfa Sayisina Gore Sirala)" << endl;
        cout << "3. Quick Sort (Kitap ID'sine Gore Sirala)" << endl;
        cout << "4. Binary Search (Kitap ID ile Hizli Arama)" << endl;
        cout << "5. Tum Algoritmalari Karsilastirmali Calistir (Demo)" << endl;
        cout << "0. Ana Menuye Don" << endl;
        cout << "Alt Seciminiz: ";

        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[Hata] Gecersiz giris! Lutfen bir sayi giriniz." << endl;
            secim = -1;
            continue;
        }

        KitapDugum* head = kitapListesiBasGetir();

        if (secim == 1) {
            int boyut = 0;
            KitapDugum* dizi = listedenDiziyeAktar(head, boyut);
            if (dizi == nullptr || boyut == 0) {
                cout << "[!] Katalogda siralanacak kitap bulunmuyor." << endl;
            } else {
                cout << "\n--- Siralama Oncesi Liste ---";
                kitapDizisiYazdir(dizi, boyut);

                SiralamaIstatistik sonuc = bubbleSortSayfa(dizi, boyut);

                cout << "\n--- Bubble Sort Sonrasi (Sayfa Sayisina Gore) ---";
                kitapDizisiYazdir(dizi, boyut);
                cout << "[Istatistik] Karsilastirma Sayisi: " << sonuc.karsilastirmaSayisi
                     << " | Takas Sayisi: " << sonuc.islemSayisi << endl;

                islemGecmisineEkle("Bubble Sort ile sayfa sayisina gore siralama yapildi");
                delete[] dizi;
            }
        } else if (secim == 2) {
            int boyut = 0;
            KitapDugum* dizi = listedenDiziyeAktar(head, boyut);
            if (dizi == nullptr || boyut == 0) {
                cout << "[!] Katalogda siralanacak kitap bulunmuyor." << endl;
            } else {
                cout << "\n--- Siralama Oncesi Liste ---";
                kitapDizisiYazdir(dizi, boyut);

                SiralamaIstatistik sonuc = insertionSortSayfa(dizi, boyut);

                cout << "\n--- Insertion Sort Sonrasi (Sayfa Sayisina Gore) ---";
                kitapDizisiYazdir(dizi, boyut);
                cout << "[Istatistik] Karsilastirma Sayisi: " << sonuc.karsilastirmaSayisi
                     << " | Kaydirma Sayisi: " << sonuc.islemSayisi << endl;

                islemGecmisineEkle("Insertion Sort ile sayfa sayisina gore siralama yapildi");
                delete[] dizi;
            }
        } else if (secim == 3) {
            int boyut = 0;
            KitapDugum* dizi = listedenDiziyeAktar(head, boyut);
            if (dizi == nullptr || boyut == 0) {
                cout << "[!] Katalogda siralanacak kitap bulunmuyor." << endl;
            } else {
                cout << "\n--- Siralama Oncesi Liste ---";
                kitapDizisiYazdir(dizi, boyut);

                SiralamaIstatistik sonuc = quickSortId(dizi, 0, boyut - 1);

                cout << "\n--- Quick Sort Sonrasi (Kitap ID'sine Gore) ---";
                kitapDizisiYazdir(dizi, boyut);
                cout << "[Istatistik] Karsilastirma Sayisi: " << sonuc.karsilastirmaSayisi
                     << " | Takas Sayisi: " << sonuc.islemSayisi << endl;

                islemGecmisineEkle("Quick Sort ile Kitap ID'sine gore siralama yapildi");
                delete[] dizi;
            }
        } else if (secim == 4) {
            int boyut = 0;
            KitapDugum* dizi = listedenDiziyeAktar(head, boyut);
            if (dizi == nullptr || boyut == 0) {
                cout << "[!] Katalogda aranacak kitap bulunmuyor." << endl;
            } else {
                // Binary Search oncesi dizinin ID'ye gore sirali olmasi zorunludur
                quickSortId(dizi, 0, boyut - 1);

                int arananId;
                cout << "Aranacak Kitap ID'sini giriniz: ";
                if (!(cin >> arananId)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "[Hata] Gecersiz ID girdiniz!" << endl;
                } else {
                    int adimSayisi = 0;
                    int indeks = binarySearchId(dizi, boyut, arananId, adimSayisi);

                    if (indeks != -1) {
                        cout << "\n[BULUNDU] Kitap Bilgileri (Adim Sayisi: " << adimSayisi << "):" << endl;
                        cout << "  ID         : " << dizi[indeks].kitapId << endl;
                        cout << "  Kitap Adi  : " << dizi[indeks].kitapAdi << endl;
                        cout << "  Yazar Adi  : " << dizi[indeks].yazarAdi << endl;
                        cout << "  Sayfa      : " << dizi[indeks].sayfaSayisi << endl;
                        islemGecmisineEkle("Binary Search ile kitap bulundu (ID: " + to_string(arananId) + ")");
                    } else {
                        cout << "\n[BULUNAMADI] ID " << arananId
                             << " katalogda mevcut degil. (Kontrol Edilen Adim: " << adimSayisi << ")" << endl;
                    }
                }
                delete[] dizi;
            }
        } else if (secim == 5) {
            modul3DemoCalistir();
        } else if (secim != 0) {
            cout << "[Hata] Gecersiz secim! Lutfen 0-5 arasi bir deger giriniz." << endl;
        }

    } while (secim != 0);
}