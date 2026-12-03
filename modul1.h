#ifndef MODUL1_H
#define MODUL1_H

#include "ortak_yapilar.h"

// Kitap listesi islemleri
void kitapEkleBasa(int id, string ad, string yazar, int sayfa);
void kitapEkleSona(int id, string ad, string yazar, int sayfa);
bool kitapEkleOncesine(int hedefId, int id, string ad, string yazar, int sayfa);
bool kitapSil(int id);

// Listeleme
void kitaplariIleriListele();
void kitaplariGeriListele();

// Katalog analizi
void katalogIstatistikleri();
void belirliSayfadanFazlaKitaplariListele(int sinir);

// Duyuru islemleri
void duyuruEkle(int id, string metin);
void duyurulariListele();

// Dosya islemleri
void kitaplariDosyayaKaydet();
void kitaplariDosyadanOku();

#endif
