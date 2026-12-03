#include<cstdio>

#define SYMULACJA_H

enum etap_przejazdu_t
{
    W_KOLEJCE,
    NA_SRODKU,
    PO_DRUGIEJ_STRONIE
};

enum kierunek_t{
    POLNOC,
    POLUDNIE,
    WSCHOD,
    ZACHOD
};

struct pojazd_t{
    int id;
    int krokPojawienia;
    etap_przejazdu_t etap;
    kierunek_t kierunek;
};

struct kolejka_t{
    pojazd_t* pojazdy;
    int liczbaPojazdow;
    int pojemnosc;
};



enum faza_t{
    FAZA_POLNOC_POLUDNIE,
    FAZA_WSCHOD_ZACHOD
};

struct sygnalizacja_t{
    faza_t aktualnaFaza;
    int czasTrwaniaFazy;
    int licznik;
};

struct skrzyzowanie_t{
    kolejka_t polnoc;
    kolejka_t poludnie;
    kolejka_t wschod;
    kolejka_t zachod;

    sygnalizacja_t sygnalizacja;

    int aktualnyKrok;
    int liczbaObsluzonych;
    int obsluzonePolnoc;
    int obsluzonePoludnie;
    int obsluzoneWschod;
    int obsluzoneZachod;
    pojazd_t* pojazdyNaSkrzyzowaniu;
    int liczbaPojazdowNaSkrzyzowaniu;
    int pojemnoscPojazdowNaSkrzyzowaniu;
};

struct zdarzenie_t{
    int krokPojawienia;
    kierunek_t kierunek;
};

struct lista_zdarzen_t{
    zdarzenie_t* zdarzenia;
    int liczbaZdarzen;
    int pojemnosc;
    int indeks;
};


void inicjalizujKolejke(kolejka_t* kolejka);
int dodajPojazd(kolejka_t* kolejka, pojazd_t pojazd);
void usunPojazd(kolejka_t* kolejka);
void zwolnijKolejke(kolejka_t* kolejka);
void inicjalizujSkrzyzowanie(skrzyzowanie_t* skrzyzowanie, int czasTrwaniaFazy);
void zwolnijSkrzyzowanie(skrzyzowanie_t* skrzyzowanie);
void aktualizujSygnalizacje(sygnalizacja_t* sygnalizacja);
int dodajPojazdDoKolejki(skrzyzowanie_t* skrzyzowanie, pojazd_t pojazd, kierunek_t kierunek);
void inicjalizujZdarzenia(lista_zdarzen_t* lista_zdarzen);
int dodajZdarzenie(lista_zdarzen_t* lista_zdarzen, zdarzenie_t zdarzenie);
void zwolnijZdarzenia(lista_zdarzen_t* lista_zdarzen);
int wczytajScenariusz(FILE *scenariusz, lista_zdarzen_t* lista_zdarzen);
int obsluzZdarzenia(lista_zdarzen_t* lista_zdarzen, skrzyzowanie_t* skrzyzowanie);
int uruchomSymulacje(skrzyzowanie_t* skrzyzowanie, lista_zdarzen_t* lista_zdarzen);
void wyswietlSkrzyzowanie(skrzyzowanie_t* skrzyzowanie);
int wprowadzPojazdNaSkrzyzowanie(skrzyzowanie_t* skrzyzowanie, pojazd_t pojazd);
void usunPojazdZeSkrzyzowania(skrzyzowanie_t* skrzyzowanie, int indeks);