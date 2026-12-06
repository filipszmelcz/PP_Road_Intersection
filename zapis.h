#ifndef ZAPIS_T
#define ZAPIS_T
#include "typy.h"
#include<cstdio>

int zapiszStan(skrzyzowanie_t* skrzyzowanie, lista_zdarzen_t* lista_zdarzen);
int wczytajStan(skrzyzowanie_t* skrzyzowanie, lista_zdarzen_t* lista_zdarzen);
int wczytajPojazd(FILE* plik, pojazd_t* pojazd);
int wczytajKolejke(FILE* plik, kolejka_t* kolejka);

#endif