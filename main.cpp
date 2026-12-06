#include <cstdio>
#include "symulacja.h"
#include <ncurses\curses.h>

int main(){
    int wynik = 0;
    int czasTrwaniaFazy;
    skrzyzowanie_t skrzyzowanie;
    lista_zdarzen_t lista_zdarzen;
    inicjalizujZdarzenia(&lista_zdarzen);
    while (true) {
        printf("Podaj czas trwania jednej fazy: ");

        int wynikOdczytu = scanf("%d", &czasTrwaniaFazy);

        if (wynikOdczytu == 1) {
            if (czasTrwaniaFazy > 0) {
                break;
            }

            printf("Czas musi byc wiekszy od zera!\n");
        }
        else if (wynikOdczytu == 0) {
            printf("Podaj liczbe, a nie tekst!\n");

            int znak;
            while ((znak = getchar()) != '\n' && znak != EOF) {
            }
        }
        else {
            printf("Nie udalo sie odczytac danych.\n");
            return 1;
        }
    }
    inicjalizujSkrzyzowanie(&skrzyzowanie, czasTrwaniaFazy);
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
            printf("\nMaksymalna dlugosc kolejki:\n");
            printf("Polnoc: %d\n", skrzyzowanie.maksymalnaKolejkaPolnoc);
            printf("Poludnie: %d\n", skrzyzowanie.maksymalnaKolejkaPoludnie);
            printf("Wschod: %d\n", skrzyzowanie.maksymalnaKolejkaWschod);
            printf("Zachod: %d\n", skrzyzowanie.maksymalnaKolejkaZachod);

            printf("\nSredni czas oczekiwania: ");

            if(skrzyzowanie.liczbaObsluzonych > 0){
                double sredniCzas = (double)skrzyzowanie.sumaCzasuOczekiwania / skrzyzowanie.liczbaObsluzonych;
                printf("%.2f krokow\n", sredniCzas);
            }
            else{
                printf("Brak obsluzonych pojazdow\n");
            }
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