#ifndef VARLIKLAR_H
#define VARLIKLAR_H

#include <string>

using namespace std;


struct Masa {
    int id;
    int numara;
    int kapasite;
    string konum;
    string durum;
};


struct MenuOgesi {
    int id;
    string ad;
    string aciklama;
    double fiyat;
    int kategori_id;
    int hazirlik_suresi;
};

struct Garson {
    int id;
    string sicil_no;
    string ad_soyad;
    string telefon;
    string vardiya;
};


struct Siparis {
    int id;
    int masa_id;
    int garson_id;
    string tarih_saat;
    string durum;
    double toplam;
};


struct MenuKategorisi {
    int id;
    string ad;
    string aciklama;
};


struct SiparisKalemi {
    int id;
    int siparis_id;
    int menu_item_id;
    int miktar;
    string notlar;
};


struct Rezervasyon {
    int id;
    int masa_id;
    string musteri_adi;
    string telefon;
    string tarih_saat;
    int kisi_sayisi;
};

#endif