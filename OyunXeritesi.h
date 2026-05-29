#pragma once


#include "constants.h"

class KoordinatXetasi : public exception {
public:
    const char* what() const throw() {
        return "Xeta: Koordinat xeriteden kenardir!";
    }
};

class TekrarAtesXetasi : public exception {
public:
    const char* what() const throw() {
        return "Bura artiq ates acilib! Basqa yer secin.";
    }
};

class OyunXeritesi {
public:
    vector<vector<char>> gemi_toru;
    vector<vector<char>> duman_toru;

    OyunXeritesi() {
        gemi_toru.resize(XERITE_OLCUSU, vector<char>(XERITE_OLCUSU, '~'));
        duman_toru.resize(XERITE_OLCUSU, vector<char>(XERITE_OLCUSU, '~'));
    }

    bool koordinatDogrudurmu(int satir, int sutun) {
        return (satir >= 0 && satir < XERITE_OLCUSU && sutun >= 0 && sutun < XERITE_OLCUSU);
    }

    bool artiqAtesAcilibmi(int satir, int sutun) {
        return (duman_toru[satir][sutun] != '~');
    }

    bool gemiVandirmi(int satir, int sutun) {
        return (gemi_toru[satir][sutun] == '#');
    }

    bool qoyaBilerem(int sətir, int sütun, int olcu, bool ufuqi) {
        if (!koordinatDogrudurmu(sətir, sütun))
            return false;
        if (ufuqi && sütun + olcu > XERITE_OLCUSU)
            return false;
        if (!ufuqi && sətir + olcu > XERITE_OLCUSU)
            return false;

        for (int i = -1; i <= olcu; i++) {
            for (int j = -1; j <= 1; j++) {
                int r = ufuqi ? sətir + j : sətir + i;
                int c = ufuqi ? sütun + i : sütun + j;
                if (koordinatDogrudurmu(r, c)) {
                    if (gemi_toru[r][c] == '#')
                        return false;
                }
            }
        }
        return true;
    }

    bool gemiYerlesdir(int sətir, int sütun, int olcu, bool ufuqi) {
        if (!qoyaBilerem(sətir, sütun, olcu, ufuqi))
            return false;
        for (int i = 0; i < olcu; i++) {
            if (ufuqi)
                gemi_toru[sətir][sütun + i] = '#';
            else
                gemi_toru[sətir + i][sütun] = '#';
        }
        return true;
    }

    bool atesEt(int sətir, int sütun) {
        if (!koordinatDogrudurmu(sətir, sütun))
            throw KoordinatXetasi();

        if (artiqAtesAcilibmi(sətir, sütun))
            throw TekrarAtesXetasi();

        if (gemiVandirmi(sətir, sütun)) {
            gemi_toru[sətir][sütun] = 'A';
            duman_toru[sətir][sütun] = 'A';
            return true;
        }

        gemi_toru[sətir][sütun] = 'M';
        duman_toru[sətir][sütun] = 'M';
        return false;
    }

    bool hamisiBatdi() {
        for (int r = 0; r < XERITE_OLCUSU; r++) {
            for (int c = 0; c < XERITE_OLCUSU; c++) {
                if (gemi_toru[r][c] == '#')
                    return false;
            }
        }
        return true;
    }
};

