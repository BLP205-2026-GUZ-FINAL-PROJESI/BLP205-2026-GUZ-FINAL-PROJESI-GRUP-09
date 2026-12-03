BLP 205 Veri Yapıları ve Algoritmalar — Final Projesi Görev Dağılımı

Kurum: Doğuş Üniversitesi Meslek Yüksekokulu — Bilgisayar Programcılığı
Grup: Grup 09
Proje Konusu: Kampüs Kütüphane ve Öğrenci Hizmetleri Yönetim Sistemi

1. Ekip Üyeleri ve Sorumlulukları

Edanur Keleş - 202507012069 - Modül 1 (Katalog, Duyuru Yönetimi ve Dosya İşlemleri)

Teslim Edilen Dosyalar: modul1.h, modul1.cpp, kitaplar.txt

Görev Tanımı: Çift yönlü bağlı liste (Doubly Linked List) ile kitap ekleme, silme, ileri/geri listeleme ve sayfa istatistikleri; dairesel bağlı liste (Circular Linked List) ile duyuru yönetimi ve fstream kullanarak kalıcı dosya okuma/yazma işlemleri gerçekleştirilmiştir.

Azra İrem Kalyoncuoğlu - 202507012020 - Modül 2 (İşlem Geçmişi ve Ödünç Bekleme Sırası)

Teslim Edilen Dosyalar: modul2.h, modul2.cpp

Görev Tanımı: Bağlı liste tabanlı yığın (Stack - LIFO) yapısı ile sistemdeki işlemlerin kayıt altına alınması ve son işlemin geri alınması (Pop/Undo); bağlı liste tabanlı kuyruk (Queue - FIFO) yapısı ile kitap bekleyen öğrencilerin sıraya alınıp yönetilmesi sağlanmıştır.

Zeynep Özdil - 202507012023 - Modül 3 (Sıralama, Arama Motoru ve Sistem Entegrasyonu)

Teslim Edilen Dosyalar: modul3.h, modul3.cpp, main.cpp, BLP205_Kutuphane.dev

Görev Tanımı: Modül 1'deki bağlı listeden dinamik dizi oluşturulmuş; Bubble Sort, Insertion Sort, Quick Sort sıralama algoritmaları, Binary Search ikili arama algoritması ve karşılaştırma/takas performans analizi kodlanmıştır. Ayrıca 4 modülün tek bir ana menü ve "Hızlı Tam Demo" altında birleştirilmesi, derleme hatalarının giderilmesi ve proje dokümantasyonu tamamlanmıştır.

Berfin Rümeysa Sevgül - 202507012107 - Modül 4 (Kampüs Rota ve Erişim Analizi)

Teslim Edilen Dosyalar: modul4.h, modul4.cpp

Görev Tanımı: Kampüs binaları arasındaki bağlantılar komşuluk listesi ve komşuluk matrisi (Graph) yapısında modellenmiş; genişlik öncelikli arama (BFS), derinlik öncelikli arama (DFS) ve iki nokta arasındaki en kısa mesafeyi hesaplayan Dijkstra algoritması geliştirilmiştir.

2. Ortak Sorumluluklar

Ortak Veri Modelleri (ortak_yapilar.h): Tüm ekip üyelerinin modülleri arasında veri aktarımını sağlayan KitapDugum, DuyuruDugum, IslemDugum ve OgrenciDugum yapıları ile modüller arası köprü fonksiyonları ekip olarak belirlenen standartlara göre ortaklaştırılmıştır.

3. Proje Süreci ve Kontrol Noktaları

1. Hafta (Tamamlandı): GitHub deposunun oluşturulması, ekip dallarının (branch) açılması ve ortak_yapilar.h veri yapıları şemasının belirlenmesi.

2. Hafta (Tamamlandı): Modül 1, Modül 2, Modül 3 ve Modül 4 kodlarının bireysel dallarda geliştirilmesi ve birim testlerinin yapılması.

3 Aralık (Tamamlandı): Tüm modüllerin main dalında birleştirilmesi, uçtan uca entegrasyon testlerinin doğrulanması ve proje dokümantasyonunun teslim edilmesi.