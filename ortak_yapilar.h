#ifndef ORTAK_YAPILAR_H
#define ORTAK_YAPILAR_H

#include <iostream>
#include <string>

using namespace std;

// ORTAK SABITLER
const string KITAP_DOSYA_ADI = "kitaplar.txt";
const char DOSYA_AYIRAC = '|';
const int KAMPUS_BIRIM_SAYISI = 6;
const int SONSUZ_MESAFE = 999999;

// MODUL 1 & MODUL 3 ORTAK YAPILARI
struct KitapDugum {
    int kitapId;
    string kitapAdi;
    string yazarAdi;
    int sayfaSayisi;
    KitapDugum* next;
    KitapDugum* prev;
};

struct KitapKayit {
    int kitapId;
    string kitapAdi;
    string yazarAdi;
    int sayfaSayisi;
};

struct DuyuruDugum {
    int duyuruId;
    string duyuruMetni;
    DuyuruDugum* next;
};

// MODUL 2
struct IslemDugum {
    string islemAciklama;
    IslemDugum* next;
};

struct OgrenciDugum {
    string ogrenciNo;
    string adSoyad;
    string talepEdilenKitap;
    OgrenciDugum* next;
};

// MODULE PROTOTYPES
void modul1Menu();
void modul1OrnekVeriYukle();
void modul1DemoCalistir();
void modul1BellekTemizle();
KitapDugum* kitapListesiBasGetir();

void modul2Menu();
void modul2OrnekVeriYukle();
void modul2DemoCalistir();
void modul2BellekTemizle();
void islemGecmisineEkle(string aciklama);

void modul3Menu();
void modul3DemoCalistir();

void modul4Menu();
void modul4OrnekVeriYukle();
void modul4DemoCalistir();

#endif
