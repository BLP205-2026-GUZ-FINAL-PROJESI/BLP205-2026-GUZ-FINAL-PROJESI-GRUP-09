#ifndef MODUL3_H
#define MODUL3_H

#include "ortak_yapilar.h"

// Siralama algoritmalarinin karsilastirma ve takas/kaydirma
struct SiralamaIstatistik {
    int karsilastirmaSayisi; 
    int islemSayisi; 
};

// birinci bagli listedeki kitaplari dinamik diziye aktarir. modül 1 ile kopru
KitapDugum* listedenDiziyeAktar(KitapDugum* head, int& boyut);

// Siralama algoritmalari
SiralamaIstatistik bubbleSortSayfa(KitapDugum dizi[], int boyut); 
SiralamaIstatistik insertionSortSayfa(KitapDugum dizi[], int boyut);
SiralamaIstatistik quickSortId(KitapDugum dizi[], int sol, int sag);

int binarySearchId(const KitapDugum dizi[], int boyut, int arananId, int& adimSayisi);

// dizideki kitaplari ekrana listeler
void kitapDizisiYazdir(const KitapDugum dizi[], int boyut); 
void modul3Menu(); 
void modul3DemoCalistir();

#endif