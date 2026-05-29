#pragma once

#include "constants.h"

class TarixceMeneceri {
public:
    static void ilkinTarixceYarat() {
        ifstream yoxla("history.json");
        if (yoxla.is_open()) {
            yoxla.close();
            return;
        }

        ofstream fayl("history.json");
        if (fayl.is_open()) {
            fayl << "[\n"
                << "  {\n    \"tarix\": \"20.05.2026\",\n    \"qalib\": \"Player 1\"\n  },\n"
                << "  {\n    \"tarix\": \"21.05.2026\",\n    \"qalib\": \"Bot\"\n  },\n"
                << "  {\n    \"tarix\": \"22.05.2026\",\n    \"qalib\": \"Player 2\"\n  }\n"
                << "]\n";
            fayl.close();
        }
    }

    static void oyunuYaddaSaxla(string qalib) {
        time_t t = time(0);
        struct tm* now = localtime(&t);
        char tarixBuf[80];
        strftime(tarixBuf, sizeof(tarixBuf), "%d.%m.%Y", now);

        vector<string> kohneQeydler;
        ifstream oxuFayli("history.json");
        string sətir;

        if (oxuFayli.is_open()) {
            while (getline(oxuFayli, sətir)) {
                if (sətir != "[" && sətir != "]") {
                    kohneQeydler.push_back(sətir);
                }
            }
            oxuFayli.close();
        }

        string yeniObyekt = "  {\n"
            "    \"tarix\": \"" + string(tarixBuf) + "\",\n"
            "    \"qalib\": \"" + qalib + "\"\n"
            "  }";

        ofstream yazFayli("history.json");
        if (yazFayli.is_open()) {
            yazFayli << "[\n";
            for (size_t i = 0; i < kohneQeydler.size(); i++) {
                string s = kohneQeydler[i];
                if (i == kohneQeydler.size() - 1 && s == "  }") {
                    yazFayli << "  },\n";
                }
                else {
                    yazFayli << s << "\n";
                }
            }
            yazFayli << yeniObyekt << "\n";
            yazFayli << "]\n";
            yazFayli.close();
        }
    }

    static void tarixçeniGoster() {
        system("cls");
        cout << "==================================================\n";
        cout << "                OYUN TARIXCESI                    \n";
        cout << "==================================================\n\n";

        ifstream fayl("history.json");
        if (!fayl.is_open()) {
            cout << " [!] Tarixce tapilmadi.\n";
        }
        else {
            string sətir;
            string tarixVal = "", qalibVal = "";
            int say = 1;

            while (getline(fayl, sətir)) {
                if ((int)sətir.find("\"tarix\":") >= 0) {
                    size_t ilk = sətir.find(": \"") + 3;
                    size_t son = sətir.find("\"", ilk);
                    tarixVal = sətir.substr(ilk, son - ilk);
                }
                else if ((int)sətir.find("\"qalib\":") >= 0) {
                    size_t ilk = sətir.find(": \"") + 3;
                    size_t son = sətir.find("\"", ilk);
                    qalibVal = sətir.substr(ilk, son - ilk);
                }

                if ((int)sətir.find("}") >= 0 && !tarixVal.empty()) {
                    cout << " " << say++ << ". " << tarixVal << "  |  QALIB: " << qalibVal << "\n";
                    cout << " ----------------------------------------------\n";
                    tarixVal = "";
                    qalibVal = "";
                }
            }
            fayl.close();
        }

        cout << "\n==================================================\n";
        cout << "Geri qayitmaq ucun ENTER duymesini basin...";
        while (_getch() != 13);
    }
};

