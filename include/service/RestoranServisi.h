#ifndef RESTORANSERVISI_H
#define RESTORANSERVISI_H

#include "../models/Varliklar.h"
#include "../repository/Depo.h"
#include "../../utils/TarihUtils.h"
#include <iostream>
#include <vector>
#include <fstream>  // Dosya okuma/yazma için eklendi
#include <sstream>  // Satır parçalamak için eklendi

class RestoranServisi {
private:
    Depo<Masa> masaDeposu;
    Depo<MenuOgesi> menuDeposu;
    Depo<Siparis> siparisDeposu;
    Depo<Garson> garsonDeposu;
    Depo<Rezervasyon> rezervasyonDeposu;
    Depo<SiparisKalemi> kalemDeposu;

public:
    void verileriYukle() {
        std::ifstream menuDosya("menu.txt");
        if (menuDosya.is_open()) {
            std::string satir;
            while (std::getline(menuDosya, satir)) {
                std::stringstream ss(satir);
                std::string id, ad, fiyat, kat, sure;

                std::getline(ss, id, ',');
                std::getline(ss, ad, ',');
                std::getline(ss, fiyat, ',');
                std::getline(ss, kat, ',');
                std::getline(ss, sure, ',');

                if(!id.empty()) {
                    menuItemEkle({std::stoi(id), ad, "Taze", std::stod(fiyat), std::stoi(kat), std::stoi(sure)});
                }
            }
            menuDosya.close();
            std::cout << "=> Menu verileri yuklendi." << std::endl;
        }

        std::ifstream masaDosya("masalar.txt");
        if (masaDosya.is_open()) {
            std::string satir;
            while (std::getline(masaDosya, satir)) {
                std::stringstream ss(satir);
                std::string id, no, kap, kon, dur;

                std::getline(ss, id, ',');
                std::getline(ss, no, ',');
                std::getline(ss, kap, ',');
                std::getline(ss, kon, ',');
                std::getline(ss, dur, ',');

                if(!id.empty()) {
                    masaEkle({std::stoi(id), std::stoi(no), std::stoi(kap), kon, dur});
                }
            }
            masaDosya.close();
            std::cout << "=> Masa verileri yuklendi." << std::endl;
        }
    }

    void masaEkle(Masa m) { masaDeposu.ekle(m); }

    void menuItemEkle(MenuOgesi item) { menuDeposu.ekle(item); }

    void siparisOlustur(int masa_id, int garson_id) {
        Masa* m = masaDeposu.idIleBul(masa_id);
        if (m != nullptr && m->durum == "Bos") {
            m->durum = "Dolu";
            Siparis s;
            s.id = siparisDeposu.tumunuGetir().size() + 1;
            s.masa_id = masa_id;
            s.garson_id = garson_id;
            s.tarih_saat = TarihUtils::bugunTarihi();
            s.durum = "Acik";
            s.toplam = 0.0;
            siparisDeposu.ekle(s);
            std::cout << "Siparis acildi. Masa artik Dolu." << std::endl;
        } else {
            std::cout << "HATA: Masa dolu veya bulunamadi!" << std::endl;
        }
    }

    void sipariseItemEkle(int siparis_id, int item_id, int miktar) {
        MenuOgesi* urun = menuDeposu.idIleBul(item_id);
        Siparis* sip = siparisDeposu.idIleBul(siparis_id);

        if (urun && sip && sip->durum == "Acik") {
            SiparisKalemi kalem;
            kalem.id = kalemDeposu.tumunuGetir().size() + 1;
            kalem.siparis_id = siparis_id;
            kalem.menu_item_id = item_id;
            kalem.miktar = miktar;
            kalemDeposu.ekle(kalem);

            sip->toplam += (urun->fiyat * miktar);
            std::cout << "=> " << miktar << " adet " << urun->ad << " hesaba eklendi. Ara Toplam: " << urun->fiyat * miktar << " TL" << std::endl;
        } else {
            std::cout << "(!) HATA: Siparis kapali veya urun bulunamadi!" << std::endl;
        }
    }

    void siparisKapat(int siparis_id) {
        Siparis* s = siparisDeposu.idIleBul(siparis_id);
        if (s) {
            s->durum = "Kapali";
            Masa* m = masaDeposu.idIleBul(s->masa_id);
            if (m) m->durum = "Bos";
            std::cout << "Siparis kapatildi. Masa bosaltildi." << std::endl;
        }
    }

    void hesapYazdir(int siparis_id) {
        Siparis* s = siparisDeposu.idIleBul(siparis_id);
        if (s) {
            std::cout << "\n================================" << std::endl;
            std::cout << "         ADISYON FISI           " << std::endl;
            std::cout << "================================" << std::endl;
            std::cout << "Siparis No: " << s->id << std::endl;
            std::cout << "Tarih     : " << s->tarih_saat << std::endl;
            std::cout << "--------------------------------" << std::endl;

            for (auto& kalem : kalemDeposu.tumunuGetir()) {
                if (kalem.siparis_id == siparis_id) {
                    MenuOgesi* urun = menuDeposu.idIleBul(kalem.menu_item_id);
                    if (urun) {
                        std::cout << urun->ad << " x " << kalem.miktar << " = " << (urun->fiyat * kalem.miktar) << " TL" << std::endl;
                    }
                }
            }

            std::cout << "--------------------------------" << std::endl;
            std::cout << "TOPLAM TUTAR: " << s->toplam << " TL" << std::endl;
            std::cout << "================================" << std::endl;
        } else {
            std::cout << "(!) Siparis bulunamadi." << std::endl;
        }
    }

    void rezervasyonYap(Rezervasyon rez) {
        for (auto& r : rezervasyonDeposu.tumunuGetir()) {
            if (r.masa_id == rez.masa_id && r.tarih_saat == rez.tarih_saat) {
                std::cout << "HATA: Bu masada o tarihte rezervasyon var!" << std::endl;
                return;
            }
        }
        rezervasyonDeposu.ekle(rez);
        std::cout << "Rezervasyon alindi." << std::endl;
    }

    void musaitMasalariGetir(int kisi_sayisi) {
        std::cout << "\n--- Uygun Masalar ---" << std::endl;
        for (auto& m : masaDeposu.tumunuGetir()) {
            if (m.durum == "Bos" && m.kapasite >= kisi_sayisi) {
                std::cout << "Masa ID: " << m.id << " | No: " << m.numara << " (" << m.konum << ")" << std::endl;
            }
        }
    }

    double gunlukCiroHesapla(std::string tarih) {
        double toplam = 0;
        for (auto& s : siparisDeposu.tumunuGetir()) {
            if (s.tarih_saat == tarih && s.durum == "Kapali") {
                toplam += s.toplam;
            }
        }
        return toplam;
    }

    void enPopulerYemekler(int n) {
        std::cout << "--- En Populer Yemekler ---" << std::endl;
        for (auto& kalem : kalemDeposu.tumunuGetir()) {
            MenuOgesi* urun = menuDeposu.idIleBul(kalem.menu_item_id);
            if(urun) std::cout << urun->ad << " satildi." << std::endl;
        }
    }

    void garsonPerformansi(int garson_id) {
        double toplam = 0;
        for (auto& s : siparisDeposu.tumunuGetir()) {
            if (s.garson_id == garson_id && s.durum == "Kapali") {
                toplam += s.toplam;
            }
        }
        std::cout << garson_id << " nolu garsonun bugunku cirosu: " << toplam << " TL" << std::endl;
    }
};
#endif