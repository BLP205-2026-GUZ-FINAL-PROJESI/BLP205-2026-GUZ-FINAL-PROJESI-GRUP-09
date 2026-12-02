BLP 205 - MODUL 4: GRAF VE KAMPUS ROTA ANALIZI

DOSYALAR
- modul4.h          : Grup projesine eklenecek fonksiyon bildirimleri
- modul4.cpp        : Modul 4 uygulama kodu
- test_modul4.cpp   : Modulu tek basina denemek icin ornek main()
- README.txt        : Bu aciklama

DEV-C++ ILE TEK BASINA CALISTIRMA
1. modul4.h, modul4.cpp ve test_modul4.cpp dosyalarini ayni klasore koyun.
2. Dev-C++ > File > New > Project > Console Application > C++ secin.
3. Bu uc dosyayi projeye ekleyin.
4. Derleyip calistirin.

KOMUT SATIRINDAN DERLEME
g++ -std=c++11 test_modul4.cpp modul4.cpp -o modul4

GRUP PROJESINE ENTEGRASYON
1. modul4.h ve modul4.cpp dosyalarini ortak GitHub deposuna ekleyin.
2. Ana programda #include "modul4.h" yazin.
3. Ana menudeki Modul 4 seceneginden modul4Menu() fonksiyonunu cagirin.
   0 secenegi kontrolu ana menuye geri verir.
4. test_modul4.cpp dosyasini grup projesine EKLEMEYIN. Bu dosya yalnizca
   tek basina test etmek icindir; cunku kendi main() fonksiyonu vardir.
5. Grup projesinde modul4.cpp dosyasini derleme projesine ekleyin.

NOTLAR
- Kod C++11 uyumludur ve Embarcadero Dev-C++ ile derlenebilecek sekilde yazilmistir.
- Kampus isimleri ve mesafeler ornek/demo verileridir. Gercek kampus planina gore
  guncellenmelidir.
- Graf cift yonlu ve agirliklidir. Mesafeler metre cinsindendir.
- Dijkstra negatif olmayan kenar agirliklariyla calisir.
- Fonksiyon isimleri gorev dagilimi tablosundaki isimlerle aynidir.
- "HizliTaramaDemo" tum grafi BFS ve DFS ile tarayan demonstrasyon fonksiyonudur.
