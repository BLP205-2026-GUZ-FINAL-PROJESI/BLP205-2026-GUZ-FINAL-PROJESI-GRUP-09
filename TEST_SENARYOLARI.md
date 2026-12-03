# BLP 205 Final Projesi — Entegrasyon ve Birim Test Senaryoları

Bu doküman, 4 modülün birleştirilmesi sonrasında gerçekleştirilen uçtan uca entegrasyon testlerini ve doğrulanmış konsol çıktılarını içerir.

---

## 1. Test Senaryosu Özeti

| Test ID | Kapsam | Giriş / İşlem | Beklenen Sonuç | Durum |
| :--- | :--- | :--- | :--- | :--- |
| **T-01** | Başlangıç Veri Yükleme | Programın başlatılması | Modül 1 için 5 örnek kitap ve 3 duyuru, Modül 2 için örnek kuyruk/yığın kayıtları, Modül 4 için 8 düğümlü kampüs grafı belleğe yüklenir. | Başarılı |
| **T-02** | Modül 1 (Bağlı Listeler) | İleri/Geri Listeleme ve İstatistikler | Çift yönlü bağlı liste baştan sona ve sondan başa doğru listelenir; toplam `1495` sayfa ve `299` ortalama hesaplanır. | Başarılı |
| **T-03** | Modül 2 (Stack & Queue) | `Dequeue` ve `Pop/Undo` | Kuyruktaki ilk öğrenci (`2025101 - Ahmet Yilmaz`) sıradan çıkarılır; işlem yığınına kaydedilir ve geri alma (`Pop`) işlemi çalışır. | Başarılı |
| **T-04** | Modül 3 (Sıralama) | Sayfa Sayısı ve ID Sıralaması | Modül 1 bağlı listesi dinamik diziye aktarılır; Bubble ve Insertion Sort sayfa sayısına göre (`112 -> 687`), Quick Sort ID'ye göre (`101 -> 105`) sıralar. | Başarılı |
| **T-05** | Modül 3 (Binary Search) | Sıralı Dizide ID Arama (`103`) | Quick Sort sonrası `ID: 103` (`Suc ve Ceza`) `2. indekste` ve `1 adımda` bulunur. | Başarılı |
| **T-06** | Modül 4 (Graf Tarama) | `Kutuphane` Düğümünden BFS & DFS | 8 kampüs noktası hem genişlik öncelikli (BFS) hem derinlik öncelikli (DFS) olarak döngüye girmeden ziyaret edilir. | Başarılı |
| **T-07** | Bellek Yönetimi & Hata Kontrolü | Geçersiz Menü Girişi ve `0` Çıkış | Harf girildiğinde `cin` tamponu temizlenir; `0` ile çıkışta dinamik bellek serbest bırakılır. | Başarılı |

---

## 2. Doğrulanmış Hızlı Tam Demo Çıktısı (`Seçim: 5`)

```text
=== MODUL 1 HIZLI DEMO (BAGLI LISTELER) ===

--- KITAP LISTESI (ILERI) ---
ID: 103 | Kitap: Suc ve Ceza | Yazar: Dostoyevski | Sayfa: 687
ID: 101 | Kitap: Kucuk Prens | Yazar: Saint-Exupery | Sayfa: 112
ID: 104 | Kitap: 1984 | Yazar: George Orwell | Sayfa: 352
ID: 102 | Kitap: Simyaci | Yazar: Paulo Coelho | Sayfa: 184
ID: 105 | Kitap: Kurk Mantolu Madonna | Yazar: Sabahattin Ali | Sayfa: 160

--- KATALOG ISTATISTIKLERI ---
Toplam kitap sayisi: 5
Toplam sayfa sayisi: 1495
Ortalama sayfa sayisi: 299
En az sayfali kitap: Kucuk Prens (112 sayfa)
En fazla sayfali kitap: Suc ve Ceza (687 sayfa)

=== MODUL 2 HIZLI DEMO (STACK & QUEUE) ===
[Peek] En ustteki islem: Ornek odunc sirasi kaydi eklendi: 2025103 - Mert Demir
[Dequeue] Siradaki ogrenciye kitap verildi: 2025101 - Ahmet Yilmaz (Suc ve Ceza)
[Pop/Undo] Yigindan cikarilan islem: Odunc verildi ve kuyruktan cikarildi: 2025101

=== MODUL 3 HIZLI DEMO (SIRALAMA VE ARAMA) ===
[1] Bubble Sort (Sayfa Sayisina Gore)    -> Karsilastirma: 10 | Takas: 7
[2] Insertion Sort (Sayfa Sayisina Gore) -> Karsilastirma: 10 | Kaydirma: 7
[3] Quick Sort (Kitap ID'sine Gore)      -> Karsilastirma: 8  | Takas: 3
[4] Binary Search (Ornek ID: 103)        -> Bulundu! Indeks: 2 | Kitap: Suc ve Ceza | Adim Sayisi: 1

=== MODUL 4 HIZLI DEMO (GRAF VE ROTA) ===
BFS ziyaret sirasi: Kutuphane -> Ogrenci Isleri -> Kantin -> Rektorluk -> Bilgisayar Lab. -> Amfi -> Spor Salonu -> Otopark -> BITTI
DFS ziyaret sirasi: Kutuphane -> Ogrenci Isleri -> Kantin -> Bilgisayar Lab. -> Amfi -> Otopark -> Spor Salonu -> Rektorluk -> BITTI