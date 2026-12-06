#include "symulacja.h"
#include "pojazdy.h"
#include "interfejs.h"
#include "zapis.h"
#include <cstdlib>
#include <ncurses/curses.h>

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

    skrzyzowanie->maksymalnaKolejkaPolnoc = 0;
    skrzyzowanie->maksymalnaKolejkaPoludnie = 0;
    skrzyzowanie->maksymalnaKolejkaWschod = 0;
    skrzyzowanie->maksymalnaKolejkaZachod = 0;
    skrzyzowanie->sumaCzasuOczekiwania = 0;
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

int uruchomSymulacje(skrzyzowanie_t* skrzyzowanie, lista_zdarzen_t* lista_zdarzen){
    int pauza = 0;
    int pojedynczyKrok = 0;
    while (lista_zdarzen->indeks < lista_zdarzen->liczbaZdarzen || skrzyzowanie->polnoc.liczbaPojazdow != 0  || skrzyzowanie->poludnie.liczbaPojazdow != 0 || skrzyzowanie->wschod.liczbaPojazdow != 0 || skrzyzowanie->zachod.liczbaPojazdow != 0 || skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu != 0){
        int klawisz = getch();
        if (klawisz == 's' || klawisz == 'S') {
            if (zapiszStan(skrzyzowanie, lista_zdarzen)) {
                mvprintw(0, 0, "Zapisano stan symulacji!");
            } else {
                mvprintw(0, 0, "Blad zapisu stanu!");
            }
            refresh();
            continue;
        }

        if (klawisz == 'l' || klawisz == 'L') {
            if (wczytajStan(skrzyzowanie, lista_zdarzen)) {
                mvprintw(0, 0, "Wczytano stan symulacji!");
            } else {
                mvprintw(0, 0, "Blad odczytu stanu!");
            }
            refresh();
            continue;
        }
        if(klawisz == 'q' || klawisz == 'Q'){
            return 1;
        }
        if (klawisz == ' ') {
            pauza = !pauza;
        }

        if (klawisz == 'n' || klawisz == 'N') {
            if (pauza) {
                pojedynczyKrok = 1;
            }
        }

        if (pauza && !pojedynczyKrok) {
            napms(100);
            continue;
        }
        if (!obsluzZdarzenia(lista_zdarzen, skrzyzowanie)){
            printf("Blad dodawania pojazdu!\n");
            return 0;
        }
        if(skrzyzowanie->polnoc.liczbaPojazdow > skrzyzowanie->maksymalnaKolejkaPolnoc){
            skrzyzowanie->maksymalnaKolejkaPolnoc = skrzyzowanie->polnoc.liczbaPojazdow;
        }

        if(skrzyzowanie->poludnie.liczbaPojazdow > skrzyzowanie->maksymalnaKolejkaPoludnie){
            skrzyzowanie->maksymalnaKolejkaPoludnie = skrzyzowanie->poludnie.liczbaPojazdow;
        }

        if(skrzyzowanie->wschod.liczbaPojazdow > skrzyzowanie->maksymalnaKolejkaWschod){
            skrzyzowanie->maksymalnaKolejkaWschod = skrzyzowanie->wschod.liczbaPojazdow;
        }

        if(skrzyzowanie->zachod.liczbaPojazdow > skrzyzowanie->maksymalnaKolejkaZachod){
            skrzyzowanie->maksymalnaKolejkaZachod = skrzyzowanie->zachod.liczbaPojazdow;
        }
        wyswietlSkrzyzowanie(skrzyzowanie);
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
                    int czasOczekiwania = skrzyzowanie->aktualnyKrok - pojazd.krokPojawienia;
                    skrzyzowanie->sumaCzasuOczekiwania += czasOczekiwania;
                    usunPojazd(&skrzyzowanie->polnoc);
                };
                
            }
            if(skrzyzowanie->poludnie.liczbaPojazdow > 0){
                pojazd_t pojazd = skrzyzowanie->poludnie.pojazdy[0];
                pojazd.etap = NA_SRODKU;
                if(wprowadzPojazdNaSkrzyzowanie(skrzyzowanie, pojazd)){
                    int czasOczekiwania = skrzyzowanie->aktualnyKrok - pojazd.krokPojawienia;
                    skrzyzowanie->sumaCzasuOczekiwania += czasOczekiwania;
                    usunPojazd(&skrzyzowanie->poludnie);
                }
            }
        }
        else if(skrzyzowanie->sygnalizacja.aktualnaFaza == FAZA_WSCHOD_ZACHOD){
            if(skrzyzowanie->wschod.liczbaPojazdow > 0){
                pojazd_t pojazd = skrzyzowanie->wschod.pojazdy[0];
                pojazd.etap = NA_SRODKU;
                if(wprowadzPojazdNaSkrzyzowanie(skrzyzowanie, pojazd)){
                    int czasOczekiwania = skrzyzowanie->aktualnyKrok - pojazd.krokPojawienia;
                    skrzyzowanie->sumaCzasuOczekiwania += czasOczekiwania;
                    usunPojazd(&skrzyzowanie->wschod);
                }
            }
            if(skrzyzowanie->zachod.liczbaPojazdow > 0){
                pojazd_t pojazd = skrzyzowanie->zachod.pojazdy[0];
                pojazd.etap = NA_SRODKU;
                if(wprowadzPojazdNaSkrzyzowanie(skrzyzowanie, pojazd)){
                    int czasOczekiwania = skrzyzowanie->aktualnyKrok - pojazd.krokPojawienia;
                    skrzyzowanie->sumaCzasuOczekiwania += czasOczekiwania;
                    usunPojazd(&skrzyzowanie->zachod);
                }
            }
            
        }
        aktualizujSygnalizacje(&skrzyzowanie->sygnalizacja);
        skrzyzowanie->aktualnyKrok++;
        pojedynczyKrok = 0;

        if (!pauza) {
            napms(2000);
        }
    }
   return 1; 
}