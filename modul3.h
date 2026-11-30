#ifndef MODUL3_H
#define MODUL3_H

#include "ortak_yapilar.h"

// Siralama algoritmalarinin karsilastirma ve takas/kaydirma
struct SiralamaIstatistik {
    int karsilastirmaSayisi; //elemanlarin kac kez kiyaslandigi
    int islemSayisi; //siralamada elemanlarin bellekte kac kez yer degistirdigi
};

// birinci bagli listedeki kitaplari dinamik diziye aktarir. modül 1 ile kopru
KitapDugum* listedenDiziyeAktar(KitapDugum* head, int& boyut);

// Siralama algoritmalari
SiralamaIstatistik bubbleSortSayfa(KitapDugum dizi[], int boyut); // kitaplari sayfa sayisina gore kucukten buyuge bubble sort(kabarcik siralamasi) ile siralar
SiralamaIstatistik insertionSortSayfa(KitapDugum dizi[], int boyut); //eklemeli siralama
SiralamaIstatistik quickSortId(KitapDugum dizi[], int sol, int sag); //Hizli siralama dizinin baslangic (sol) ve bitis (sag) indekslerini parametre olarak alıyor

int binarySearchId(const KitapDugum dizi[], int boyut, int arananId, int& adimSayisi); //ikili arama algoritmasi ıd ye gore sirali dizi gerektirir

// dizideki kitaplari ekrana listeler
void kitapDizisiYazdir(const KitapDugum dizi[], int boyut); // const verileri sadece okur degistirmez
void modul3Menu(); //konsol menusu
void modul3DemoCalistir(); // void geriye deger dondurmez

#endif // MODUL3_H