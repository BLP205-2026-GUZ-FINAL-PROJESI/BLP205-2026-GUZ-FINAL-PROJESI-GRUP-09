# BLP 205 Veri Yapıları ve Algoritmalar — Final Projesi (Grup 09)
**Doğuş Üniversitesi Meslek Yüksekokulu — Bilgisayar Programcılığı**  
**Proje Konusu:** Kampüs Kütüphane ve Öğrenci Hizmetleri Yönetim Sistemi

---

## Proje Hakkında
Bu proje, temel ve ileri düzey veri yapılarının (`Doubly Linked List`, `Circular Linked List`, `Stack`, `Queue`, `Graph`) ve klasik sıralama/arama algoritmalarının (`Bubble Sort`, `Insertion Sort`, `Quick Sort`, `Binary Search`, `BFS`, `DFS`, `Dijkstra`) tek bir C++ konsol uygulaması altında entegre biçimde çalışmasını sağlayan modüler bir kütüphane ve kampüs yönetim sistemidir.

---

## Dosya ve Modül Yapısı

| Dosya | Modül / Görev | Kullanılan Veri Yapıları ve Algoritmalar |
| :--- | :--- | :--- |
| `ortak_yapilar.h` | Ortak Veri Modelleri | `KitapDugum`, `DuyuruDugum`, `IslemDugum`, `OgrenciDugum` yapıları ve ortak prototipler |
| `main.cpp` | Ana Menü & Entegrasyon | Tüm modüllerin başlatılması, ana menü yönetimi ve 4 modüllü Hızlı Tam Demo |
| `modul1.h` / `modul1.cpp` | **Modül 1:** Katalog ve Duyuru Yönetimi | Çift Yönlü Bağlı Liste (`Doubly Linked List`), Dairesel Bağlı Liste (`Circular Linked List`), Dosya I/O (`kitaplar.txt`) |
| `modul2.h` / `modul2.cpp` | **Modül 2:** İşlem Geçmişi ve Ödünç Sırası | Bağlı Liste Tabanlı Yığın (`Stack` - LIFO) ve Kuyruk (`Queue` - FIFO) |
| `modul3.h` / `modul3.cpp` | **Modül 3:** Sıralama ve Arama Motoru | Dinamik Dizi Dönüşümü, `Bubble Sort`, `Insertion Sort`, `Quick Sort`, `Binary Search` ve performans analizi |
| `modul4.h` / `modul4.cpp` | **Modül 4:** Kampüs Rota ve Erişim Analizi | Komşuluk Listesi ve Matrisi (`Graph`), `BFS`, `DFS`, `Dijkstra` En Kısa Yol Algoritması |

---

## Kurulum ve Çalıştırma (Dev-C++ / MinGW)

1. Depodaki tüm `.h` ve `.cpp` dosyalarının aynı ana dizinde bulunduğundan emin olun.
2. **`BLP205_Kutuphane.dev`** proje dosyasını **Embarcadero Dev-C++** ile açın.
3. Sol taraftaki **Project** ağacında `main.cpp`, `modul1.cpp`, `modul2.cpp`, `modul3.cpp` ve `modul4.cpp` dosyalarının ekli olduğunu doğrulayın.
4. **`F11` (Derle ve Çalıştır)** tuşuna basarak programı başlatın.
5. Ana menüden **`[5] HIZLI TAM DEMO`** seçeneğini girerek tüm modüllerin entegre çalışmasını tek seferde test edebilirsiniz.