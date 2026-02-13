#include <iostream>
#include <string>
#include <vector>
#include "service/RestoranServisi.h"

using namespace std;

void tabletMenuGoster() {
    cout << "\n=======================================" << endl;
    cout << "      YINANC RESTORAN POS         " << endl;
    cout << "=======================================" << endl;
    cout << "1 - Yeni Masa Ekle" << endl;
    cout << "2 - Menuye Yemek Ekle" << endl;
    cout << "3 - Musait Masalari Gor" << endl;
    cout << "4 - Yeni Siparis Ac" << endl;
    cout << "5 - Masaya Yemek/Icecek Ekle" << endl;
    cout << "6 - Hesap Ozeti Yazdir" << endl;
    cout << "7 - Siparis Kapat / Masa Bosalt" << endl;
    cout << "8 - Rezervasyon Yap" << endl;
    cout << "9 - Gunluk Ciro Raporu" << endl;
    cout << "10- En Populer Yemekler" << endl;
    cout << "11- Garson Performans Analizi" << endl;
    cout << "0 - Sistemi Kapat" << endl;
    cout << "---------------------------------------" << endl;
    cout << "Seciminiz: ";
}

int main() {
    RestoranServisi servis;

    // --- KRITIK ADIM: Dosyalardaki verileri sisteme yukle ---
    // Bu metod menu.txt ve masalar.txt dosyalarini okur.
    servis.verileriYukle();

    int secim = -1;
    while (secim != 0) {
        tabletMenuGoster();

        if (!(cin >> secim)) { // Hatali giris kontrolü
            cin.clear();
            cin.ignore(100, '\n');
            continue;
        }

        switch (secim) {
            case 1: {
                int id, no, kap; string kon;
                cout << "Masa ID, No, Kapasite ve Konum: "; cin >> id >> no >> kap >> kon;
                servis.masaEkle({id, no, kap, kon, "Bos"});
                break;
            }
            case 2: {
                int id; string ad; double fiyat;
                cout << "Urun ID, Ad ve Fiyat: "; cin >> id >> ad >> fiyat;
                servis.menuItemEkle({id, ad, "Taze", fiyat, 1, 15});
                break;
            }
            case 3: {
                int kisi; cout << "Kac kisilik yer aranıyor? "; cin >> kisi;
                servis.musaitMasalariGetir(kisi);
                break;
            }
            case 4: {
                int mId, gId; cout << "Masa ID ve Garson ID: "; cin >> mId >> gId;
                servis.siparisOlustur(mId, gId);
                break;
            }
            case 5: {
                int sId, uId, adet;
                cout << "Siparis ID, Urun ID ve Adet: "; cin >> sId >> uId >> adet;
                servis.sipariseItemEkle(sId, uId, adet);
                break;
            }
            case 6: {
                int sId; cout << "Hangi Siparisin Hesabi? "; cin >> sId;
                servis.hesapYazdir(sId);
                break;
            }
            case 7: {
                int sId; cout << "Kapatilacak Siparis ID: "; cin >> sId;
                servis.siparisKapat(sId);
                break;
            }
            case 8: {
                int mId; string ad, tarih;
                cout << "Musteri Adi: "; cin >> ad;
                cout << "Tarih (YYYY-MM-DD): "; cin >> tarih;
                cout << "Masa ID: "; cin >> mId;
                servis.rezervasyonYap({1, mId, ad, "555-0000", tarih, 4});
                break;
            }
            case 9: {
                string bugun = TarihUtils::bugunTarihi();
                cout << "Bugunun (" << bugun << ") Toplam Cirosu: " << servis.gunlukCiroHesapla(bugun) << " TL" << endl;
                break;
            }
            case 10: {
                servis.enPopulerYemekler(3);
                break;
            }
            case 11: {
                int gId; cout << "Performansina bakilacak Garson ID: "; cin >> gId;
                servis.garsonPerformansi(gId);
                break;
            }
        }
    }

    cout << "Sistemden cikiliyor... Iyi mesailer!" << endl;
    return 0;
}