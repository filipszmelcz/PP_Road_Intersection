#include "symulacja.h"
#include <cstdlib>
#include <cstring>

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

int dodajPojazdDoSkrzyzowania(skrzyzowanie_t* skrzyzowanie, pojazd_t pojazd, kierunek_t kierunek){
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

void inicjalizujZdarzenia(lista_zdarzen_t* lista_zdarzen){
    lista_zdarzen->zdarzenia = NULL;
    lista_zdarzen->liczbaZdarzen = 0;
    lista_zdarzen->pojemnosc = 0; 
}

void zwolnijZdarzenia(lista_zdarzen_t* lista_zdarzen){
    free(lista_zdarzen->zdarzenia);

    lista_zdarzen->zdarzenia = NULL;
    lista_zdarzen->liczbaZdarzen = 0;
    lista_zdarzen->pojemnosc = 0;
}

int dodajZdarzenie(lista_zdarzen_t* lista_zdarzen, zdarzenie_t zdarzenie){
    if(lista_zdarzen->pojemnosc == lista_zdarzen->liczbaZdarzen){
        int nowaPojemnosc;
        if(lista_zdarzen->pojemnosc == 0){
            nowaPojemnosc = 4;
        }else{
            nowaPojemnosc = lista_zdarzen->pojemnosc * 2;
        }
        zdarzenie_t* noweZdarzenia;

        if (lista_zdarzen->pojemnosc == 0){
            noweZdarzenia = (zdarzenie_t*)malloc(nowaPojemnosc * sizeof(zdarzenie_t));
        }else{
            noweZdarzenia = (zdarzenie_t*)realloc(lista_zdarzen->zdarzenia, nowaPojemnosc * sizeof(zdarzenie_t));
        }
        if (noweZdarzenia == NULL){
            return 0;
        }
        lista_zdarzen->zdarzenia = noweZdarzenia;
        lista_zdarzen->pojemnosc = nowaPojemnosc;

    }

    lista_zdarzen->zdarzenia[lista_zdarzen->liczbaZdarzen] = zdarzenie;
    lista_zdarzen->liczbaZdarzen++;

    return 1;
}

int wczytajScenariusz(FILE *scenariusz, lista_zdarzen_t* lista_zdarzen){
    int krok;
    char kierunek[10];
    int poprzedni_krok = 0;
    while(true){
        int wynikOdczytu = fscanf(scenariusz, "%d %9s", &krok, kierunek);
        if(wynikOdczytu == 2){
            kierunek_t kierunekPojazdu;
            zdarzenie_t zdarzenie;
            if(krok >= poprzedni_krok){
                poprzedni_krok = krok;
                if(strcmp(kierunek, "POLNOC") == 0){
                    kierunekPojazdu = POLNOC;
                }
                else if(strcmp(kierunek, "POLUDNIE") == 0){
                    kierunekPojazdu = POLUDNIE;
                }
                else if(strcmp(kierunek, "WSCHOD") == 0){
                    kierunekPojazdu = WSCHOD;
                }
                else if(strcmp(kierunek, "ZACHOD") == 0){
                    kierunekPojazdu = ZACHOD;
                }
                else{
                    return 0;
                }
                zdarzenie.krokPojawienia = krok;
                zdarzenie.kierunek = kierunekPojazdu;
                if(dodajZdarzenie(lista_zdarzen, zdarzenie) != 1){
                    return 0;
                }
            }
            else{
                return 0;
            } 
        }
        else if(wynikOdczytu == EOF){
            if(feof(scenariusz)){
                return 1;
            }else{
                return 0;
            }
        }
        else{
            return 0;
        }
    }

}