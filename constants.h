#pragma once

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <vector>     
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <fstream>    
using namespace std;

#define YUXARI  72
#define ASAGI   80
#define SAGA    77
#define SOLA    75

const int XERITE_OLCUSU = 10;

inline int duymeOxu() {
    int c = _getch();
    if (c == 0 || c == 224) {
        int c2 = _getch();
        if (c2 == YUXARI)
            return YUXARI;
        if (c2 == ASAGI)
            return ASAGI;
        if (c2 == SOLA)
            return SOLA;
        if (c2 == SAGA)
            return SAGA;
    }
    return c;
}

