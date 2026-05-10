#include <iostream>
#include <string>   //stringi dönüştürebilmek için
#include <locale.h> //türkçe karakterler için gerekli
using namespace std;

// Ürün yapısı farklı türden veri tiplerini depolar ve alan açar
struct Urun
{
    string adi;
    int stokMiktari;
    float alisFiyati;
    float kdvOrani;
    float satisFiyati;
};
int main()
{
    srand(time(0));               // rastgele değerlerin tekrar etmemesi için
    setlocale(LC_ALL, "Turkish"); // türkçe karakter kullanabilmek için

    string firmaurun =      // ayıracagımız ifadeleri tek bir string ile yapar (ödevde böyle istenmiş)
        "fare,20,51.00,20," // sonlarda virgül kullanmazsak satısı yazmaz
        "mikrofon,10,89.50,18,"
        "cep telefonu,5,66.40,18,"
        "laptop,10,120.00,18,"
        "masaüstü bilgisayar,8,450.00,20,"
        "tablet,12,300.00,18,"
        "klavye,15,75.00,18,"
        "monitör,9,200.00,18,"
        "yazıcı,7,500.00,20,"
        "usb bellek,25,30.00,18,"
        "hard disk,10,80.00,18,"
        "modem,6,150.00,20,"
        "kamera,10,60.00,18,"
        "hoparlör,8,100.00,18,"
        "şarj cihazı,20,40.00,18,"
        "powerbank,12,90.00,18,"
        "kablo,30,10.00,18,"
        "şarj kablosu,15,50.00,18,"
        "telefon kılıfı,18,70.00,18,"
        "oyun konsolu,5,250.00,20,";

    char ayirici = ','; // Ayırıcı karakter
    string sb = "";     // Geçici string
    Urun urunler[20];   // Ürün yapısı dizisi
    int urunSayisi = 0; // Ürün sayısını tutacak

    // Firmaurun stringini ayır ve ürüne dönüştür
    int alan = 0; // 0: ad, 1: stok, 2: alış fiyatı, 3: kdv oranı 4:satıs
    for (int i = 0; i < firmaurun.size(); i++)
    {
        if (firmaurun[i] != ayirici)
        {
            sb += firmaurun[i];
        }
        else
        {
            switch (alan)
            {
            case 0:
                urunler[urunSayisi].adi = sb;
                break;
            case 1:
                urunler[urunSayisi].stokMiktari = stoi(sb);
                break;
            case 2:
                urunler[urunSayisi].alisFiyati = stof(sb);
                break;
            case 3:
                urunler[urunSayisi].kdvOrani = stof(sb);
                urunler[urunSayisi].satisFiyati = 0.0; // Satış fiyatını baslatma
                urunSayisi++;
                alan = -1; // case 3 bitince bir artırıldıgı ıcın -1 verirsek 1 artırıldıgında case 0 dan baslar
                break;
            }
            alan++; // her break ifadesinde sırayla stok mik,alış f... geçiş yapar.
            sb.clear();
        }
    }
    // Genel masraflar
    float kira = 10000.0, personel = 20000.0, elektrik = 500.0, su = 200.0, diger = 800.0;
    float aylikGider = kira + personel + elektrik + su + diger;

    // Yıllık işlem
    float yillikKar = 0.0;
    for (int ay = 1; ay <= 12; ay++)
    {
        cout << ay << ".Ay" << endl;

        float aylikKazanc = 0.0;
        string enCokSatilan, enAzSatilan;
        float toplamSatisGeliri = 0.0;
        float toplamSatisGideri = 0.0;
        int maxSatilanadet = 0, minSatilan = INT_MAX; // max satilana intmax yazarsak zaten sonuc intmax olur bu yuzden 0la baslat

        for (int i = 0; i < urunSayisi; i++)
        {
            // Satış fiyatını hesapla
            float minYuzde = 0.30, maxYuzde = 0.50;             // alış fiyatı+(alış fiyatının min%30-max%50)
            float rastgeleYuzde = (rand() % 21) / 100.0 + 0.30; // 21 yazarak (0,21) dedik ve yüze bölüp ondalıklı halıyle min degeri topladık
            urunler[i].satisFiyati = urunler[i].alisFiyati * (1 + rastgeleYuzde);

            // Günlük satış miktarını hesapla
            int minSatis = urunler[i].stokMiktari * 0.60;
            int maxSatis = urunler[i].stokMiktari * 0.80;
            int satilanMiktar = minSatis + rand() % (maxSatis - minSatis + 1); // stok miktarının %60-%80 arasında rastgele bir değer seçer.

            // Aylık kazancı güncelle
            aylikKazanc += satilanMiktar * urunler[i].satisFiyati;
            toplamSatisGeliri += satilanMiktar * urunler[i].satisFiyati;
            toplamSatisGideri += satilanMiktar * urunler[i].alisFiyati;

            // En çok ve en az satılan ürünleri belirle
            if (satilanMiktar > maxSatilanadet)
            {
                maxSatilanadet = satilanMiktar;
                enCokSatilan = urunler[i].adi;
            }
            if (satilanMiktar < minSatilan)
            {
                minSatilan = satilanMiktar;
                enAzSatilan = urunler[i].adi;
            }
            // Stok miktarını güncelle
            int kalanStok = urunler[i].stokMiktari - satilanMiktar;
            int minEkStok = satilanMiktar * 0.70;
            int maxEkStok = satilanMiktar * 1.00;
            urunler[i].stokMiktari = 2 * kalanStok + (minEkStok + rand() % (maxEkStok - minEkStok + 1));
        }
        float aylikNetKar = toplamSatisGeliri - (toplamSatisGideri + aylikGider);
        yillikKar += aylikNetKar;

        // Aylık verilerin çıktıları
        cout << "Aylık toplam satış geliri: " << toplamSatisGeliri << " TL" << endl;
        cout << "Aylık toplam mal alım maliyeti: " << toplamSatisGideri << " TL" << endl;
        cout << "Aylık giderler: " << aylikGider << " TL" << endl;
        cout << "Aylık net kar: " << aylikNetKar << " TL" << endl;
        cout << "En çok satılan ürün: " << enCokSatilan << " (" << maxSatilanadet << " adet)" << endl;
        cout << "En az satılan ürün: " << enAzSatilan << " (" << minSatilan << " adet)" << endl;
    }
    // Yıllık sonuç
    cout << "Yıl sonu toplam kar: " << yillikKar << " TL" << endl;

    return 0;
}
