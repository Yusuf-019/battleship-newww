#pragma once



#include "constants.h"
#include "OyunXeritesi.h"

class Oyuncu {
public:
    string oyuncu_adi;
    int oyuncu_tipi;
    OyunXeritesi xerite;
    int kursor_satir, kursor_sutun;

    Oyuncu(string ad, int tip) {
        oyuncu_adi = ad;
        oyuncu_tipi = tip;
        kursor_satir = 0;
        kursor_sutun = 0;
    }

    virtual void gemileriQur() = 0;
    virtual bool hucumEt(OyunXeritesi& reqibXerite) = 0;
    virtual ~Oyuncu() {}
};

class ElLeOynayanOyuncu : public Oyuncu {
public:
    ElLeOynayanOyuncu(string ad) : Oyuncu(ad, 0) {}

    void gemileriQur() {
        vector<int> gemi_olculeri = { 3, 3, 2, 2, 2, 1, 1, 1, 1 };
        bool ufuqi = true;
        int r = 0, c = 0;

        for (size_t i = 0; i < gemi_olculeri.size(); i++) {
            bool qoyuldu = false;
            while (!qoyuldu) {
                system("cls");
                cout << "\n=== " << oyuncu_adi << " - GEMILERI YERLESDIR ===\n\n";
                cout << "Gemi olcusu: " << gemi_olculeri[i] << " xana\n";
                cout << "Oxlar: Terpet | R: Donder | ENTER: Onayla\n\n";

                bool uygundur = xerite.qoyaBilerem(r, c, gemi_olculeri[i], ufuqi);

                cout << "    A B C D E F G H I J\n";
                for (int row = 0; row < XERITE_OLCUSU; row++) {
                    if (row + 1 < 10)
                        cout << " " << row + 1 << "|";
                    else
                        cout << row + 1 << "|";

                    for (int col = 0; col < XERITE_OLCUSU; col++) {
                        bool kursorBuradadir = ufuqi ? (row == r && col >= c && col < c + gemi_olculeri[i])
                            : (col == c && row >= r && row < r + gemi_olculeri[i]);
                        if (kursorBuradadir) {
                            if (uygundur) {
                                cout << "<>";
                            }
                            else {
                                cout << "XX";
                            }
                        }
                        else {
                            if (xerite.gemi_toru[row][col] == '#') {
                                cout << "##";
                            }
                            else {
                                cout << " ~";
                            }
                        }
                    }
                    cout << "|\n";
                }

                int duyme = duymeOxu();
                if (duyme == YUXARI && r > 0)
                    r--;
                else if (duyme == ASAGI && r < XERITE_OLCUSU - 1)
                    r++;
                else if (duyme == SOLA && c > 0)
                    c--;
                else if (duyme == SAGA && c < XERITE_OLCUSU - 1)
                    c++;
                else if (duyme == 'r' || duyme == 'R')
                    ufuqi = !ufuqi;
                else if (duyme == 13) {
                    if (xerite.gemiYerlesdir(r, c, gemi_olculeri[i], ufuqi)) {
                        qoyuldu = true;
                    }
                }
            }
        }
    }

    bool hucumEt(OyunXeritesi& reqibXerite) {
        return false;
    }
};

class AvtoOynayanOyuncu : public Oyuncu {
public:
    AvtoOynayanOyuncu(string ad) : Oyuncu(ad, 1) {
        gemileriQur();
    }

    void gemileriQur() {
        vector<int> gemi_olculeri = { 3, 3, 2, 2, 2, 1, 1, 1, 1 };
        for (size_t i = 0; i < gemi_olculeri.size(); i++) {
            while (true) {
                int r = rand() % XERITE_OLCUSU;
                int c = rand() % XERITE_OLCUSU;
                bool ufuqi = rand() % 2;
                if (xerite.gemiYerlesdir(r, c, gemi_olculeri[i], ufuqi))
                    break;
            }
        }
    }
    bool hucumEt(OyunXeritesi& reqibXerite) {
        return false;
    }
};

class BotOyuncu : public Oyuncu {
public:
    BotOyuncu(string ad) : Oyuncu(ad, 2) {
        gemileriQur();
    }

    void gemileriQur() {
        vector<int> gemi_olculeri = { 3, 3, 2, 2, 2, 1, 1, 1, 1 };
        for (size_t i = 0; i < gemi_olculeri.size(); i++) {
            while (true) {
                int r = rand() % XERITE_OLCUSU;
                int c = rand() % XERITE_OLCUSU;
                bool ufuqi = rand() % 2;
                if (xerite.gemiYerlesdir(r, c, gemi_olculeri[i], ufuqi))
                    break;
            }
        }
    }

    bool hucumEt(OyunXeritesi& reqibXerite) {
        while (true) {
            int r = rand() % XERITE_OLCUSU;
            int c = rand() % XERITE_OLCUSU;
            if (!reqibXerite.artiqAtesAcilibmi(r, c)) {
                kursor_satir = r;
                kursor_sutun = c;
                return reqibXerite.atesEt(r, c);
            }
        }
    }
};

