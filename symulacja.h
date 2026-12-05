#ifndef SYMULACJA_H
#define SYMULACJA_H

#include<cstdio>
#include "typy.h"

void inicjalizujSkrzyzowanie(skrzyzowanie_t* skrzyzowanie, int czasTrwaniaFazy);
void zwolnijSkrzyzowanie(skrzyzowanie_t* skrzyzowanie);
void aktualizujSygnalizacje(sygnalizacja_t* sygnalizacja);
void inicjalizujZdarzenia(lista_zdarzen_t* lista_zdarzen);
int dodajZdarzenie(lista_zdarzen_t* lista_zdarzen, zdarzenie_t zdarzenie);
void zwolnijZdarzenia(lista_zdarzen_t* lista_zdarzen);
int wczytajScenariusz(FILE *scenariusz, lista_zdarzen_t* lista_zdarzen);
int obsluzZdarzenia(lista_zdarzen_t* lista_zdarzen, skrzyzowanie_t* skrzyzowanie);
int uruchomSymulacje(skrzyzowanie_t* skrzyzowanie, lista_zdarzen_t* lista_zdarzen);
void wyswietlSkrzyzowanie(skrzyzowanie_t* skrzyzowanie);
void wyswietlSwiatlo(int y, int x, int zielone);

#endif