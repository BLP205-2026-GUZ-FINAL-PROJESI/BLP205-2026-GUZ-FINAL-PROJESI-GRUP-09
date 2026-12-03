#include <iostream>
#include <limits>
#include "ortak_yapilar.h"
#include "modul1.h"
#include "modul2.h"
#include "modul3.h"
#include "modul4.h"

using namespace std;

// Modul 1 icin baslangic kitap ve duyuru verilerini yukler
void baslangicVerileriniYukle() {
    if (kitapListesiBasGetir() == nullptr) {
        kitapEkleSona(103, "Suc ve Ceza", "Dostoyevski", 687);
        kitapEkleSona(101, "Kucuk Prens", "Saint-Exupery", 112);
        kitapEkleSona(104, "1984", "George Orwell", 352);
        kitapEkleSona(102, "Simyaci", "Paulo Coelho", 184);
        kitapEkleSona(105, "Kurk Mantolu Madonna", "Sabahattin Ali", 160);

        duyuruEkle(1, "Vize haftasi kutuphane 24 saat aciktir.");
        duyuruEkle(2, "Odunc kitap iade suresi 15 gundur.");
        duyuruEkle(3, "Yeni akademik yayinlar 2. katta hizmete acildi.");
    }
}

int main() {
    baslangicVerileriniYukle();
    modul2OrnekVeriYukle();
    komsuListesiOlustur();

    int secim = -1;
    do {
        cout << "\n=======================================================" << endl;
        cout << " DOGUS UNIVERSITESI MYO - BLP 205 VERI YAPILARI PROJESI" << endl;
        cout << "     KAMPUS KUTUPHANE VE OGRENCI HIZMETLERI SISTEMI" << endl;
        cout << "=======================================================" << endl;
        cout << "[1] MODUL 1: Bagli Listeler (Cift Yonlu & Dairesel) ve Dosya" << endl;
        cout << "[2] MODUL 2: Yigin (Stack) ve Kuyruk (Queue)" << endl;
        cout << "[3] MODUL 3: Siralama ve Arama Algoritmalari" << endl;
        cout << "[4] MODUL 4: Graf (Matris, BFS, DFS, Dijkstra En Kisa Yol)" << endl;
        cout << "[5] HIZLI TAM DEMO: 4 Modulun Tum Fonksiyonlarini Calistir" << endl;
        cout << "[0] Bellegi Temizle (delete) ve Cikis" << endl;
        cout << "Seciminiz: ";

        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[Hata] Gecersiz giris! Lutfen 0-5 arasi bir sayi giriniz." << endl;
            secim = -1;
            continue;
        }

        switch (secim) {
            case 1:
                modul1Menu();
                break;
            case 2:
                modul2Menu();
                break;
            case 3:
                modul3Menu();
                break;
            case 4:
                modul4Menu();
                break;
            case 5:
                cout << "\n=== MODUL 1 HIZLI DEMO (BAGLI LISTELER) ===" << endl;
                kitaplariIleriListele();
                kitaplariGeriListele();
                katalogIstatistikleri();
                duyurulariListele();

                modul2DemoCalistir();
                modul3DemoCalistir();

                cout << "\n=== MODUL 4 HIZLI DEMO (GRAF VE ROTA) ===" << endl;
                HizliTaramaDemo();
                break;
            case 0:
                modul2BellekTemizle();
                cout << "[Bilgi] Dinamik bellek temizlendi. Program sonlandiriliyor..." << endl;
                break;
            default:
                cout << "[Hata] Gecersiz secim! Lutfen 0-5 arasi bir deger giriniz." << endl;
                break;
        }
    } while (secim != 0);

    return 0;
}