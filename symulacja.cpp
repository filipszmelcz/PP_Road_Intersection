#include "symulacja.h"
#include <cstdlib>
#include <cstring>
#include <ncurses/curses.h>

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

void usunPojazd(kolejka_t* kolejka){
    if (kolejka->liczbaPojazdow == 0){
        return;
    }

    for (int i = 0; i < kolejka->liczbaPojazdow - 1; i++){
        kolejka->pojazdy[i] = kolejka->pojazdy[i + 1];
    }

    kolejka->liczbaPojazdow--;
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
    skrzyzowanie->obsluzonePolnoc = 0;
    skrzyzowanie->obsluzonePoludnie = 0;
    skrzyzowanie->obsluzoneWschod = 0;
    skrzyzowanie->obsluzoneZachod = 0;

    skrzyzowanie->pojazdyNaSkrzyzowaniu = NULL;
    skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu = 0;
    skrzyzowanie->pojemnoscPojazdowNaSkrzyzowaniu = 0;
}

void zwolnijSkrzyzowanie(skrzyzowanie_t* skrzyzowanie){
    zwolnijKolejke(&skrzyzowanie->polnoc);
    zwolnijKolejke(&skrzyzowanie->poludnie);
    zwolnijKolejke(&skrzyzowanie->wschod);
    zwolnijKolejke(&skrzyzowanie->zachod);
    free(skrzyzowanie->pojazdyNaSkrzyzowaniu);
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

int obsluzZdarzenia(lista_zdarzen_t* lista_zdarzen, skrzyzowanie_t* skrzyzowanie){
    if(lista_zdarzen->indeks >= lista_zdarzen->liczbaZdarzen){
        return 1;
    }
    while (lista_zdarzen->indeks < lista_zdarzen->liczbaZdarzen && skrzyzowanie->aktualnyKrok == lista_zdarzen->zdarzenia[lista_zdarzen->indeks].krokPojawienia){
        pojazd_t nowyPojazd;
        nowyPojazd.id = lista_zdarzen->indeks;
        nowyPojazd.krokPojawienia = skrzyzowanie->aktualnyKrok;
        nowyPojazd.etap = W_KOLEJCE;
        nowyPojazd.kierunek = lista_zdarzen->zdarzenia[lista_zdarzen->indeks].kierunek;
        if(dodajPojazdDoKolejki(skrzyzowanie, nowyPojazd, lista_zdarzen->zdarzenia[lista_zdarzen->indeks].kierunek)){
            lista_zdarzen->indeks++;
        }else{
            return 0;
        }
    }
    return 1;

}

void wyswietlSkrzyzowanie(skrzyzowanie_t* skrzyzowanie) {
    clear();

    mvprintw(1, 23, "POLNOC");
    mvprintw(15, 22, "POLUDNIE");
    mvprintw(7, 2, "ZACHOD");
    mvprintw(7, 48, "WSCHOD");

    for (int i = 2; i < 13; i++) {
        mvprintw(i, 25, "|");
    }

    mvprintw(7, 12, "---------------------------");

    mvprintw(7, 25, "+");

    refresh();
}

int uruchomSymulacje(skrzyzowanie_t* skrzyzowanie, lista_zdarzen_t* lista_zdarzen){
    while (lista_zdarzen->indeks < lista_zdarzen->liczbaZdarzen || skrzyzowanie->polnoc.liczbaPojazdow != 0  || skrzyzowanie->poludnie.liczbaPojazdow != 0 || skrzyzowanie->wschod.liczbaPojazdow != 0 || skrzyzowanie->zachod.liczbaPojazdow != 0 || skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu != 0){
        printf("Krok: %d\n", skrzyzowanie->aktualnyKrok);
        if (!obsluzZdarzenia(lista_zdarzen, skrzyzowanie))
        {
            printf("Blad dodawania pojazdu!\n");
            return 0;
        }

        for(int i = 0; i < skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu; i++){
            if(skrzyzowanie->pojazdyNaSkrzyzowaniu[i].etap == NA_SRODKU){
                skrzyzowanie->pojazdyNaSkrzyzowaniu[i].etap = PO_DRUGIEJ_STRONIE;
            }
            else if(skrzyzowanie->pojazdyNaSkrzyzowaniu[i].etap == PO_DRUGIEJ_STRONIE){
                kierunek_t kierunek = skrzyzowanie->pojazdyNaSkrzyzowaniu[i].kierunek;
                usunPojazdZeSkrzyzowania(skrzyzowanie, i);
                i--;
                skrzyzowanie->liczbaObsluzonych++;
                if(kierunek == POLNOC){
                    skrzyzowanie->obsluzonePolnoc++;
                }
                else if(kierunek == POLUDNIE){
                    skrzyzowanie->obsluzonePoludnie++;
                }
                else if(kierunek == WSCHOD){
                    skrzyzowanie->obsluzoneWschod++;
                }
                else if(kierunek == ZACHOD){
                    skrzyzowanie->obsluzoneZachod++;
                }
            }
        }
        if(skrzyzowanie->sygnalizacja.aktualnaFaza == FAZA_POLNOC_POLUDNIE){
            if(skrzyzowanie->polnoc.liczbaPojazdow > 0){
                pojazd_t pojazd = skrzyzowanie->polnoc.pojazdy[0];
                pojazd.etap = NA_SRODKU;
                if(wprowadzPojazdNaSkrzyzowanie(skrzyzowanie, pojazd)){
                    usunPojazd(&skrzyzowanie->polnoc);
                };
                
            }
            if(skrzyzowanie->poludnie.liczbaPojazdow > 0){
                usunPojazd(&skrzyzowanie->poludnie);
                skrzyzowanie->liczbaObsluzonych++;
                skrzyzowanie->obsluzonePoludnie++;
            }
        }
        else if(skrzyzowanie->sygnalizacja.aktualnaFaza == FAZA_WSCHOD_ZACHOD){
            if(skrzyzowanie->wschod.liczbaPojazdow > 0){
                usunPojazd(&skrzyzowanie->wschod);
                skrzyzowanie->liczbaObsluzonych++;
                skrzyzowanie->obsluzoneWschod++;
            }
            if(skrzyzowanie->zachod.liczbaPojazdow > 0){
                usunPojazd(&skrzyzowanie->zachod);
                skrzyzowanie->liczbaObsluzonych++;
                skrzyzowanie->obsluzoneZachod++;
            }
        }
        wyswietlSkrzyzowanie(skrzyzowanie);
        napms(2000);
        aktualizujSygnalizacje(&skrzyzowanie->sygnalizacja);
        skrzyzowanie->aktualnyKrok++;
    }
    return 1;
}