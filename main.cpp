#include "ortak_yapilar.h"
#include <iostream>

using namespace std;

void islemGecmisineEkle(string aciklama) {
    cout << "[ISLEM GECMISI] " << aciklama << endl;
}

int main() {
    modul1OrnekVeriYukle();

    modul1Menu();

    modul1BellekTemizle();

    return 0;
}