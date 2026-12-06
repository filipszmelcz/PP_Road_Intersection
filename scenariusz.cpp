#include "scenariusz.h"
#include <cstdlib>
#include <cstring>

void inicjalizujZdarzenia(lista_zdarzen_t* lista_zdarzen){
    lista_zdarzen->zdarzenia = NULL;
    lista_zdarzen->liczbaZdarzen = 0;
    lista_zdarzen->pojemnosc = 0; 
    lista_zdarzen->indeks = 0;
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
            if(feof(scenariusz) && lista_zdarzen->liczbaZdarzen > 0){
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