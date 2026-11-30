#include <iostream>
#include "modul4.h"

using namespace std;

int main() {
    int secim;

    komsuListesiOlustur();

    do {
        cout << "\n========================================\n";
        cout << "     KAMPUS ROTA ANALIZ SISTEMI\n";
        cout << "     BLP 205 - MODUL 4\n";
        cout << "========================================\n";
        cout << "1. Komusuluk matrisini yazdir\n";
        cout << "2. BFS gezinme\n";
        cout << "3. DFS gezinme\n";
        cout << "4. Dijkstra en kisa yol\n";
        cout << "5. Hizli tarama demosu\n";
        cout << "0. Cikis\n";
        cout << "Seciminiz: ";

        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Lutfen sayisal bir secim girin.\n";
            continue;
        }

        switch (secim) {
            case 1: matrisYazdir(); break;
            case 2: bfsGezinme(); break;
            case 3: dfsGezinme(); break;
            case 4: dijkstraEnKisaYol(); break;
            case 5: HizliTaramaDemo(); break;
            case 0: cout << "Programdan cikiliyor.\n"; break;
            default: cout << "Gecersiz secim!\n";
        }
    } while (secim != 0);

    return 0;
}
