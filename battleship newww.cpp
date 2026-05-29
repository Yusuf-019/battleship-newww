
#include "constants.h"
#include "TarixceMeneceri.h"
#include "OyunMeneceri.h"

int main() {
    srand(time(0));

    TarixceMeneceri::ilkinTarixceYarat();

    vector<string> anaMenyu = { "Oyuna basla", "Oyun Tarixcesi", "Cixis" };
    vector<string> rejimMenyusu = { "Manual (Ozun qoy)", "Auto (Avtomatik qurulum)", "Bot (Komputer)" };

    while (true) {
        int anaSecim = oxluMenyuSecimi("BATTLESHIP OYUNU", anaMenyu);
        if (anaSecim == 2)
            break;

        if (anaSecim == 1) {
            TarixceMeneceri::tarixçeniGoster();
        }

        if (anaSecim == 0) {
            int secim1 = oxluMenyuSecimi("Player 1 Rejimi", rejimMenyusu);
            Oyuncu* p1 = nullptr;
            if (secim1 == 0)
                p1 = new ElLeOynayanOyuncu("Player 1");
            else if (secim1 == 1)
                p1 = new AvtoOynayanOyuncu("Player 1");
            else
                p1 = new BotOyuncu("Player 1");

            int secim2 = oxluMenyuSecimi("Player 2 Rejimi", rejimMenyusu);
            Oyuncu* p2 = nullptr;
            if (secim2 == 0)
                p2 = new ElLeOynayanOyuncu("Player 2");
            else if (secim2 == 1)
                p2 = new AvtoOynayanOyuncu("Player 2");
            else
                p2 = new BotOyuncu("Player 2");

            OyunMeneceri oyun(p1, p2);
            oyun.oyunuBaslat();
        }
    }
    return 0;
}