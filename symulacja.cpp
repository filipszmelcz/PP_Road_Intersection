#include "symulacja.h"
#include <cstdlib>

void inicjalizujKolejke(kolejka_t* kolejka){
    kolejka->pojazdy = NULL;
    kolejka->liczbaPojazdow = 0;
    kolejka->pojemnosc = 0;
}

int dodajPojazd(kolejka_t* kolejka, pojazd_t pojazd){
    if (kolejka->liczbaPojazdow == kolejka->pojemnosc){
        int nowaPojemnosc;

        if (kolejka->pojemnosc == 0){
            nowaPojemnosc = 4;
        }else{
            nowaPojemnosc = kolejka->pojemnosc * 2;
        }
        pojazd_t* nowePojazdy;

        if (kolejka->pojemnosc == 0){
            nowePojazdy = (pojazd_t*)malloc(nowaPojemnosc * sizeof(pojazd_t));
        }
        else{
            nowePojazdy = (pojazd_t*)realloc(kolejka->pojazdy, nowaPojemnosc * sizeof(pojazd_t));
        }
        if (nowePojazdy == NULL){
            return 0;
        }

        kolejka->pojazdy = nowePojazdy;
        kolejka->pojemnosc = nowaPojemnosc;
    }

    kolejka->pojazdy[kolejka->liczbaPojazdow] = pojazd;
    kolejka->liczbaPojazdow++;

    return 1;
}

void usunPojazd(kolejka_t* kolejka){
    if (kolejka->liczbaPojazdow == 0){
        return;
    }

    for (int i = 0; i < kolejka->liczbaPojazdow - 1; i++){
        kolejka->pojazdy[i] = kolejka->pojazdy[i + 1];
    }

    kolejka->liczbaPojazdow--;
}

void zwolnijKolejke(kolejka_t* kolejka){
    free(kolejka->pojazdy);

    kolejka->pojazdy = NULL;
    kolejka->liczbaPojazdow = 0;
    kolejka->pojemnosc = 0;
}

void inicjalizujSkrzyzowanie(skrzyzowanie_t* skrzyzowanie, int czasTrwaniaFazy){
    inicjalizujKolejke(&skrzyzowanie->polnoc);
    inicjalizujKolejke(&skrzyzowanie->poludnie);
    inicjalizujKolejke(&skrzyzowanie->wschod);
    inicjalizujKolejke(&skrzyzowanie->zachod);

    skrzyzowanie->sygnalizacja.aktualnaFaza = FAZA_POLNOC_POLUDNIE;
    skrzyzowanie->sygnalizacja.czasTrwaniaFazy = czasTrwaniaFazy;
    skrzyzowanie->sygnalizacja.licznik = 0;

    skrzyzowanie->aktualnyKrok = 0;
    skrzyzowanie->liczbaObsluzonych = 0;
}

void zwolnijSkrzyzowanie(skrzyzowanie_t* skrzyzowanie){
    zwolnijKolejke(&skrzyzowanie->polnoc);
    zwolnijKolejke(&skrzyzowanie->poludnie);
    zwolnijKolejke(&skrzyzowanie->wschod);
    zwolnijKolejke(&skrzyzowanie->zachod);
}

void aktualizujSygnalizacje(sygnalizacja_t* sygnalizacja){
    sygnalizacja->licznik++;

    if (sygnalizacja->licznik >= sygnalizacja->czasTrwaniaFazy){
        sygnalizacja->licznik = 0;

        if (sygnalizacja->aktualnaFaza == FAZA_POLNOC_POLUDNIE){
            sygnalizacja->aktualnaFaza = FAZA_WSCHOD_ZACHOD;   
        }
        else{
            sygnalizacja->aktualnaFaza = FAZA_POLNOC_POLUDNIE;
        }
            
    }
}