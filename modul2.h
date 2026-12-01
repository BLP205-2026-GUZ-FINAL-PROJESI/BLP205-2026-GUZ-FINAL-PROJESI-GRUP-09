#ifndef MODUL2_H
#define MODUL2_H

#include <string>
#include "ortak_yapilar.h"

using namespace std;

// ============================================================================
// MODUL 2 IC YARDIMCI FONKSIYON PROTOTIPLERI (YIGIN / STACK & KUYRUK / QUEUE)
// ============================================================================

// Yigin (Stack - Islem Gecmisi) islemleri
void islemYigininaEkle(const string& aciklama);
bool islemYiginindanCikar(string& cikarilanAciklama);
bool sonIslemiGor(string& enUstAciklama);
void islemGecmisiniListele();
bool islemYiginiBosMu();

// Kuyruk (Queue - Odunc Bekleme Sirasi) islemleri
void oduncKuyrugunaEkle(const string& ogrenciNo, const string& adSoyad, const string& talepEdilenKitap);
bool siradakiOgrenciyiCikar(OgrenciDugum& cikarilanOgrenci);
void bekleyenKuyruguListele();
bool oduncKuyruguBosMu();

// Konsol giris yardimcilari
int tamSayiOku(const string& mesaj);
string satirOku(const string& mesaj);

#endif // MODUL2_H