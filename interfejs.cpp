#include "interfejs.h"
#include <ncurses/curses.h>


void wyswietlSwiatlo(int y, int x, int zielone){
    if (zielone) {
        mvprintw(y, x, "[G]");
    }
    else {
        mvprintw(y, x, "[R]");
    }
}

void wyswietlSkrzyzowanie(skrzyzowanie_t* skrzyzowanie){
    clear();
    mvprintw(0, 0, "Krok: %d", skrzyzowanie->aktualnyKrok);
    int wysokosc, szerokosc;
    getmaxyx(stdscr, wysokosc, szerokosc);

    int srodekY = wysokosc / 2;
    int srodekX = szerokosc / 2;

    int polowaDrogi = 3;
    int dlugoscWlotu = 7;

    int lewa = srodekX - polowaDrogi;
    int prawa = srodekX + polowaDrogi;
    int gora = srodekY - polowaDrogi;
    int dol = srodekY + polowaDrogi;

    if (wysokosc < 20 || szerokosc < 55) {
        mvprintw(0, 0, "Powieksz okno terminala!");
        refresh();
        return;
    }

    mvprintw(1, 2, "SYMULACJA SKRZYZOWANIA");

    for (int y = gora - dlugoscWlotu; y <= dol + dlugoscWlotu; y++) {
        mvaddch(y, lewa, '|');
        mvaddch(y, prawa, '|');
    }

    for (int x = lewa - dlugoscWlotu; x <= prawa + dlugoscWlotu; x++) {
        mvaddch(gora, x, '-');
        mvaddch(dol, x, '-');
    }

    for (int y = gora - dlugoscWlotu; y < gora; y++) {
        mvaddch(y, srodekX, ':');
    }

    for (int y = dol + 1; y <= dol + dlugoscWlotu; y++) {
        mvaddch(y, srodekX, ':');
    }

    for (int x = lewa - dlugoscWlotu; x < lewa; x++) {
        mvaddch(srodekY, x, ':');
    }

    for (int x = prawa + 1; x <= prawa + dlugoscWlotu; x++) {
        mvaddch(srodekY, x, ':');
    }

    mvprintw(gora - dlugoscWlotu - 2, srodekX - 3, "POLNOC");
    mvprintw(dol + dlugoscWlotu + 1, srodekX - 4, "POLUDNIE");
    mvprintw(srodekY - 1, lewa - dlugoscWlotu - 8, "ZACHOD");
    mvprintw(srodekY - 1, prawa + dlugoscWlotu + 2, "WSCHOD");

    int polnocPoludnie = skrzyzowanie->sygnalizacja.aktualnaFaza == FAZA_POLNOC_POLUDNIE;

    wyswietlSwiatlo(gora - 1, srodekX - 6, polnocPoludnie);
    wyswietlSwiatlo(dol + 1, srodekX + 5, polnocPoludnie);

    wyswietlSwiatlo(srodekY + 3, lewa - 7, !polnocPoludnie);
    wyswietlSwiatlo(srodekY - 3, prawa + 5, !polnocPoludnie);
    
    mvaddch(srodekY, srodekX, '+');

    for (int i = 0; i < skrzyzowanie->polnoc.liczbaPojazdow && i < 4; i++) {
        int y = gora - 2 - i * 2;
        mvprintw(y, srodekX - 2, "%02d",skrzyzowanie->polnoc.pojazdy[i].id);
    }

    for (int i = 0; i < skrzyzowanie->poludnie.liczbaPojazdow && i < 4; i++) {
        int y = dol + 2 + i * 2;
        mvprintw(y, srodekX + 1, "%02d",skrzyzowanie->poludnie.pojazdy[i].id);
    }

    for (int i = 0; i < skrzyzowanie->zachod.liczbaPojazdow && i < 4; i++) {
        int x = lewa - 3 - i * 3;
        mvprintw(srodekY + 2, x, "%02d",skrzyzowanie->zachod.pojazdy[i].id);

    }

    for (int i = 0; i < skrzyzowanie->wschod.liczbaPojazdow && i < 4; i++) {
        int x = prawa + 2 + i * 3;
        mvprintw(srodekY - 2, x, "%02d",skrzyzowanie->wschod.pojazdy[i].id);
    }

    for (int i = 0; i < skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu; i++) {
        pojazd_t pojazd = skrzyzowanie->pojazdyNaSkrzyzowaniu[i];


        if (pojazd.etap == NA_SRODKU) {
            if (pojazd.kierunek == POLNOC) {
                mvprintw(srodekY, srodekX - 2, "%02d",pojazd.id);
            }
            else if (pojazd.kierunek == POLUDNIE) {
                mvprintw(srodekY, srodekX + 1, "%02d",pojazd.id);
            }
            else if (pojazd.kierunek == WSCHOD) {
                mvprintw(srodekY - 2, srodekX , "%02d",pojazd.id);
            }
            else if (pojazd.kierunek == ZACHOD) {
                mvprintw(srodekY + 2, srodekX , "%02d",pojazd.id);
            }
        }
        else if (pojazd.etap == PO_DRUGIEJ_STRONIE) {
            if (pojazd.kierunek == POLNOC) {
                mvprintw(srodekY + 5, srodekX - 2, "%02d",pojazd.id);
            }
            else if (pojazd.kierunek == POLUDNIE) {
                mvprintw(srodekY - 5, srodekX + 1, "%02d",pojazd.id);
            }
            else if (pojazd.kierunek == WSCHOD) {
                mvprintw(srodekY - 2, srodekX - 6, "%02d",pojazd.id);
            }
            else if (pojazd.kierunek == ZACHOD) {
                mvprintw(srodekY + 2, srodekX + 6, "%02d",pojazd.id);
            }
        }
    }

    refresh();
}