#include "modul4.h"

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <limits>

using namespace std;

namespace {
    const int DUGUM_SAYISI = 8;
    const int YOK = 0; // 0: dogrudan yol yok

    const string birimler[DUGUM_SAYISI] = {
        "Kutuphane",
        "Ogrenci Isleri",
        "Kantin",
        "Bilgisayar Lab.",
        "Rektorluk",
        "Spor Salonu",
        "Amfi",
        "Otopark"
    };

    int matris[DUGUM_SAYISI][DUGUM_SAYISI];
    bool grafHazir = false;

    void grafKontrolEt() {
        if (!grafHazir) {
            komsuListesiOlustur();
        }
    }

    void birimleriYazdir() {
        cout << "\nKampus birimleri:\n";
        for (int i = 0; i < DUGUM_SAYISI; ++i) {
            cout << "  " << i << " - " << birimler[i] << '\n';
        }
    }

    int birimSec(const string& mesaj) {
        int secim;
        while (true) {
            cout << mesaj;
            if (cin >> secim && secim >= 0 && secim < DUGUM_SAYISI) {
                return secim;
            }

            if (cin.eof() || cin.bad()) return -1;

            cout << "Hatali secim! 0 ile " << DUGUM_SAYISI - 1
                 << " arasinda bir numara girin.\n";

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }

    void bfsCalistir(int baslangic, bool tumBilesenler) {
        bool ziyaret[DUGUM_SAYISI] = { false };
        queue<int> kuyruk;

        cout << "\nBFS ziyaret sirasi: ";
        kuyruk.push(baslangic);
        ziyaret[baslangic] = true;

        while (!kuyruk.empty()) {
            int mevcut = kuyruk.front();
            kuyruk.pop();
            cout << birimler[mevcut];

            bool ilkKomu = true;
            for (int i = 0; i < DUGUM_SAYISI; ++i) {
                if (matris[mevcut][i] > 0 && !ziyaret[i]) {
                    ziyaret[i] = true;
                    kuyruk.push(i);
                }
            }
            cout << " -> ";
        }

        if (tumBilesenler) {
            for (int i = 0; i < DUGUM_SAYISI; ++i) {
                if (!ziyaret[i]) {
                    cout << "[ayri bolge] " << birimler[i] << " -> ";
                    ziyaret[i] = true;
                    kuyruk.push(i);
                    while (!kuyruk.empty()) {
                        int mevcut = kuyruk.front();
                        kuyruk.pop();
                        for (int j = 0; j < DUGUM_SAYISI; ++j) {
                            if (matris[mevcut][j] > 0 && !ziyaret[j]) {
                                ziyaret[j] = true;
                                kuyruk.push(j);
                                cout << birimler[j] << " -> ";
                            }
                        }
                    }
                }
            }
        }
        cout << "BITTI\n";
    }

    void dfsYardimci(int mevcut, bool ziyaret[]) {
        ziyaret[mevcut] = true;
        cout << birimler[mevcut] << " -> ";

        for (int i = 0; i < DUGUM_SAYISI; ++i) {
            if (matris[mevcut][i] > 0 && !ziyaret[i]) {
                dfsYardimci(i, ziyaret);
            }
        }
    }

    void dfsCalistir(int baslangic, bool tumBilesenler) {
        bool ziyaret[DUGUM_SAYISI] = { false };
        cout << "\nDFS ziyaret sirasi: ";
        dfsYardimci(baslangic, ziyaret);

        if (tumBilesenler) {
            for (int i = 0; i < DUGUM_SAYISI; ++i) {
                if (!ziyaret[i]) {
                    cout << "[ayri bolge] ";
                    dfsYardimci(i, ziyaret);
                }
            }
        }
        cout << "BITTI\n";
    }
}

void komsuListesiOlustur() {
    // Once matrisi sifirla.
    for (int i = 0; i < DUGUM_SAYISI; ++i) {
        for (int j = 0; j < DUGUM_SAYISI; ++j) {
            matris[i][j] = 0;
        }
    }

    // Agirlikli, cift yonlu kampus yollari (metre).
    // Her yol iki yone de eklenir.
    matris[0][1] = matris[1][0] = 180; // Kutuphane - Ogrenci Isleri
    matris[0][2] = matris[2][0] = 100; // Kutuphane - Kantin
    matris[1][4] = matris[4][1] = 120; // Ogrenci Isleri - Rektorluk
    matris[2][3] = matris[3][2] = 150; // Kantin - Bilgisayar Lab.
    matris[2][6] = matris[6][2] = 210; // Kantin - Amfi
    matris[3][6] = matris[6][3] = 90;  // Bilgisayar Lab. - Amfi
    matris[4][5] = matris[5][4] = 260; // Rektorluk - Spor Salonu
    matris[5][7] = matris[7][5] = 140; // Spor Salonu - Otopark
    matris[6][7] = matris[7][6] = 170; // Amfi - Otopark
    matris[1][2] = matris[2][1] = 160; // Ogrenci Isleri - Kantin

    grafHazir = true;
    cout << "Kampus komsuluk matrisi ve yol baglantilari olusturuldu.\n";
}

void matrisYazdir() {
    grafKontrolEt();

    cout << "\n========== KOMSUMLUK MATRISI (metre) ==========\n";
    cout << "                 ";
    for (int i = 0; i < DUGUM_SAYISI; ++i) {
        cout.width(8);
        cout << i;
    }
    cout << "\n";

    for (int i = 0; i < DUGUM_SAYISI; ++i) {
        cout.width(2);
        cout << i << " - " << birimler[i];
        for (int j = 0; j < DUGUM_SAYISI; ++j) {
            cout.width(8);
            cout << matris[i][j];
        }
        cout << '\n';
    }
    cout << "Not: 0, iki birim arasinda dogrudan yol olmadigini gosterir.\n";
}

void bfsGezinme() {
    grafKontrolEt();
    birimleriYazdir();
    int baslangic = birimSec("BFS baslangic birimi numarasi: ");
    if (baslangic < 0) return;
    bfsCalistir(baslangic, false);
}

void dfsGezinme() {
    grafKontrolEt();
    birimleriYazdir();
    int baslangic = birimSec("DFS baslangic birimi numarasi: ");
    if (baslangic < 0) return;
    dfsCalistir(baslangic, false);
}

void dijkstraEnKisaYol() {
    grafKontrolEt();
    birimleriYazdir();

    int baslangic = birimSec("Baslangic birimi numarasi: ");
    if (baslangic < 0) return;
    int hedef = birimSec("Hedef birimi numarasi: ");
    if (hedef < 0) return;

    const int INF = numeric_limits<int>::max();
    int uzaklik[DUGUM_SAYISI];
    int onceki[DUGUM_SAYISI];
    bool kesin[DUGUM_SAYISI] = { false };

    for (int i = 0; i < DUGUM_SAYISI; ++i) {
        uzaklik[i] = INF;
        onceki[i] = -1;
    }
    uzaklik[baslangic] = 0;

    // Dijkstra: negatif olmayan kenar agirliklari icin en kisa yol.
    for (int tur = 0; tur < DUGUM_SAYISI; ++tur) {
        int u = -1;
        int enKucuk = INF;

        for (int i = 0; i < DUGUM_SAYISI; ++i) {
            if (!kesin[i] && uzaklik[i] < enKucuk) {
                enKucuk = uzaklik[i];
                u = i;
            }
        }

        if (u == -1) break;
        kesin[u] = true;

        for (int v = 0; v < DUGUM_SAYISI; ++v) {
            if (matris[u][v] > 0 && !kesin[v] &&
                uzaklik[u] != INF &&
                uzaklik[u] + matris[u][v] < uzaklik[v]) {
                uzaklik[v] = uzaklik[u] + matris[u][v];
                onceki[v] = u;
            }
        }
    }

    cout << "\n========== DIJKSTRA EN KISA YOL ==========\n";
    if (uzaklik[hedef] == INF) {
        cout << birimler[baslangic] << " ile " << birimler[hedef]
             << " arasinda yol bulunamadi.\n";
        return;
    }

    vector<int> yol;
    for (int v = hedef; v != -1; v = onceki[v]) {
        yol.push_back(v);
    }

    cout << "Rota: ";
    for (int i = static_cast<int>(yol.size()) - 1; i >= 0; --i) {
        cout << birimler[yol[i]];
        if (i > 0) cout << " -> ";
    }
    cout << "\nToplam mesafe: " << uzaklik[hedef] << " metre\n";
}

void HizliTaramaDemo() {
    grafKontrolEt();
    cout << "\n========== HIZLI TARAMA DEMOSU ==========\n";
    cout << "Grafin tum dugumleri BFS mantigiyla taraniyor.\n";
    cout << "Baslangic dugumu: " << birimler[0] << '\n';
    bfsCalistir(0, true);

    cout << "\nGrafin tum dugumleri DFS mantigiyla taraniyor.\n";
    cout << "Baslangic dugumu: " << birimler[0] << '\n';
    dfsCalistir(0, true);
}

void modul4Menu() {
    while (cin) {
        cout << "\n========================================\n";
        cout << "     KAMPUS ROTA ANALIZ SISTEMI\n";
        cout << "     BLP 205 - MODUL 4\n";
        cout << "========================================\n";
        cout << "1. Komsuluk matrisini yazdir\n";
        cout << "2. BFS gezinme\n";
        cout << "3. DFS gezinme\n";
        cout << "4. Dijkstra en kisa yol\n";
        cout << "5. Hizli tarama demosu\n";
        cout << "0. Ana menuye don\n";
        cout << "Seciminiz: ";

        int secim;
        if (!(cin >> secim)) {
            if (cin.eof() || cin.bad()) return;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Lutfen sayisal bir secim girin.\n";
            continue;
        }

        switch (secim) {
            case 1: matrisYazdir(); break;
            case 2: bfsGezinme(); break;
            case 3: dfsGezinme(); break;
            case 4: dijkstraEnKisaYol(); break;
            case 5: HizliTaramaDemo(); break;
            case 0: return;
            default: cout << "Gecersiz secim!\n";
        }
    }
}
