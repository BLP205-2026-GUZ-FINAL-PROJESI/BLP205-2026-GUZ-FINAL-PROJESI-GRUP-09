#include <iostream>
#include <limits>
#include "ortak_yapilar.h"
#include "modul2.h"

using namespace std;

// ============================================================================
// DIGER MODULLER ICIN GECICI YER TUTUCU (STUB) TANIMLAR
// (Modul 1, 3 ve 4 dosyalari projeye eklendiginde bunlar cikarilabilir)
// ============================================================================
void modul1Menu() {
    cout << "\n[Bilgi] Modul 1 henuz bu derlemeye dahil edilmedi." << endl;
}
void modul1OrnekVeriYukle() {}
void modul1DemoCalistir() {
    cout << "[Bilgi] Modul 1 demosu aktif degil." << endl;
}
void modul1BellekTemizle() {}
KitapDugum* kitapListesiBasGetir() {
    return nullptr;
}

void modul3Menu() {
    cout << "\n[Bilgi] Modul 3 henuz bu derlemeye dahil edilmedi." << endl;
}
void modul3DemoCalistir() {
    cout << "[Bilgi] Modul 3 demosu aktif degil." << endl;
}

void modul4Menu() {
    cout << "\n[Bilgi] Modul 4 henuz bu derlemeye dahil edilmedi." << endl;
}
void modul4OrnekVeriYukle() {}
void modul4DemoCalistir() {
    cout << "[Bilgi] Modul 4 demosu aktif degil." << endl;
}

// ============================================================================
// ANA MENU (MODUL 2 TEST ODAKLI)
// ============================================================================
int main() {
    int secim = -1;

    do {
        cout << "\n==========================================" << endl;
        cout << "   KAMPUS KUTUPHANESI - ANA TEST MENUSU    " << endl;
        cout << "==========================================" << endl;
        cout << "1. Modul 2 Menusu (Stack & Queue)" << endl;
        cout << "2. Modul 2 Ornek Veri Yukle" << endl;
        cout << "3. Modul 2 Hizli Demo Calistir" << endl;
        cout << "0. Cikis ve Bellek Temizligi" << endl;
        cout << "Seciminiz: ";

        if (!(cin >> secim)) {
            cout << "[Hata] Lutfen gecerli bir sayi giriniz." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            secim = -1;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (secim) {
            case 1:
                modul2Menu();
                break;
            case 2:
                modul2OrnekVeriYukle();
                break;
            case 3:
                modul2DemoCalistir();
                break;
            case 0:
                modul2BellekTemizle();
                modul1BellekTemizle();
                cout << "[OK] Bellek temizlendi, programdan cikiliyor..." << endl;
                break;
            default:
                cout << "[Hata] Gecersiz secim. 0-3 arasinda bir deger girin." << endl;
                break;
        }
    } while (secim != 0);

    return 0;
}