#include <cstdio>
#include "symulacja.h"
#include <ncurses\curses.h>

int main(){
    int wynik = 0;
    skrzyzowanie_t skrzyzowanie;
    lista_zdarzen_t lista_zdarzen;
    inicjalizujZdarzenia(&lista_zdarzen);
    inicjalizujSkrzyzowanie(&skrzyzowanie, 5);
    FILE* scenariusz = fopen("scenariusz.txt", "r");

    
    if(scenariusz == NULL){
        printf("Wczytanie scenariusza nie powiodlo sie!");
        wynik = 1;
    }
    else if(wczytajScenariusz(scenariusz, &lista_zdarzen)){
        printf("Wczytanie scenariusza powiodlo sie!\n");
        initscr();
        nodelay(stdscr, TRUE);
        int wynikSymulacji = uruchomSymulacje(&skrzyzowanie, &lista_zdarzen);
        nodelay(stdscr, FALSE);
        endwin();
        if(wynikSymulacji){
            printf("===========================\n");
            printf("Podsumowanie:\n");
            printf("Liczba obsluzonych pojazdow na wlocie Polnocnym: %d\n", skrzyzowanie.obsluzonePolnoc);
            printf("Liczba obsluzonych pojazdow na wlocie Poludniowym: %d\n", skrzyzowanie.obsluzonePoludnie);
            printf("Liczba obsluzonych pojazdow na wlocie Wschodnim: %d\n", skrzyzowanie.obsluzoneWschod);
            printf("Liczba obsluzonych pojazdow na wlocie Zachodnim: %d\n", skrzyzowanie.obsluzoneZachod);
            printf("Liczba wszystkich obsluzonych pojazdow: %d\n", skrzyzowanie.liczbaObsluzonych);
            printf("Liczba krokow: %d\n", skrzyzowanie.aktualnyKrok-1);
        }
        else{
            printf("Symulacja sie nie powiodla!\n");
            wynik = 1;
        }
        
    }
    else{
        printf("Wczytanie scenariusza nie powiodlo sie!");
        wynik = 1;
    }
    if(scenariusz != NULL){
        fclose(scenariusz);
    }
    zwolnijSkrzyzowanie(&skrzyzowanie);
    zwolnijZdarzenia(&lista_zdarzen);
    return wynik;
}