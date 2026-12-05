#include "pojazdy.h"
#include <stdlib.h>

void inicjalizujKolejke(kolejka_t* kolejka){
    kolejka->pojazdy = NULL;
    kolejka->liczbaPojazdow = 0;
    kolejka->pojemnosc = 0;
}

void zwolnijKolejke(kolejka_t* kolejka){
    free(kolejka->pojazdy);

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
        }else{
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

int dodajPojazdDoKolejki(skrzyzowanie_t* skrzyzowanie, pojazd_t pojazd, kierunek_t kierunek){
    switch (kierunek)
    {
        case POLNOC:
            return dodajPojazd(&skrzyzowanie->polnoc, pojazd);

        case POLUDNIE:
            return dodajPojazd(&skrzyzowanie->poludnie, pojazd);

        case WSCHOD:
            return dodajPojazd(&skrzyzowanie->wschod, pojazd);

        case ZACHOD:
            return dodajPojazd(&skrzyzowanie->zachod, pojazd);

        default:
            return 0;
    }
}

int wprowadzPojazdNaSkrzyzowanie(skrzyzowanie_t* skrzyzowanie, pojazd_t pojazd){
    if(skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu == skrzyzowanie->pojemnoscPojazdowNaSkrzyzowaniu){
        int nowaPojemnosc;
        if(skrzyzowanie->pojemnoscPojazdowNaSkrzyzowaniu == 0){
            nowaPojemnosc = 4;
        }
        else{
            nowaPojemnosc = skrzyzowanie->pojemnoscPojazdowNaSkrzyzowaniu *2;
        }

        pojazd_t* nowePojazdy;
        
        if(skrzyzowanie->pojemnoscPojazdowNaSkrzyzowaniu == 0){
            nowePojazdy = (pojazd_t*)malloc(nowaPojemnosc * sizeof(pojazd_t));
        }
        else{
            nowePojazdy = (pojazd_t*)realloc(skrzyzowanie->pojazdyNaSkrzyzowaniu, nowaPojemnosc * sizeof(pojazd_t));
        }
        if(nowePojazdy == NULL){
            return 0;
        }
        skrzyzowanie->pojazdyNaSkrzyzowaniu = nowePojazdy;
        skrzyzowanie->pojemnoscPojazdowNaSkrzyzowaniu = nowaPojemnosc;
    }
    skrzyzowanie->pojazdyNaSkrzyzowaniu[skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu] = pojazd;
    skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu++;

    return 1;
}

void usunPojazdZeSkrzyzowania(skrzyzowanie_t* skrzyzowanie, int indeks){
    if(indeks < 0 || indeks >= skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu){
        return;
    }
    for(int i = indeks; i < skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu-1; i++){
        skrzyzowanie->pojazdyNaSkrzyzowaniu[i] = skrzyzowanie->pojazdyNaSkrzyzowaniu[i+1];
    }
    skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu--;
}