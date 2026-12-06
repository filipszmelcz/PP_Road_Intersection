#include "zapis.h"
#include<cstdio>
#include<cstdlib>

int zapiszStan(skrzyzowanie_t* skrzyzowanie, lista_zdarzen_t* lista_zdarzen){
    FILE* plik = fopen("zapis.txt", "w");

    if (plik == NULL) {
        return 0;
    }

    fprintf(plik, "%d %d %d %d %d %d %d %d %d %d %d\n",
        skrzyzowanie->aktualnyKrok,
        skrzyzowanie->sygnalizacja.aktualnaFaza,
        skrzyzowanie->sygnalizacja.licznik,
        skrzyzowanie->liczbaObsluzonych,
        skrzyzowanie->obsluzonePolnoc,
        skrzyzowanie->obsluzonePoludnie,
        skrzyzowanie->obsluzoneWschod,
        skrzyzowanie->obsluzoneZachod,
        skrzyzowanie->sumaCzasuOczekiwania,
        lista_zdarzen->indeks,
        skrzyzowanie->sygnalizacja.czasTrwaniaFazy
    );

    kolejka_t* kolejki[4] = {
        &skrzyzowanie->polnoc,
        &skrzyzowanie->poludnie,
        &skrzyzowanie->wschod,
        &skrzyzowanie->zachod
    };

    for (int i = 0; i < 4; i++) {
        fprintf(plik, "%d\n", kolejki[i]->liczbaPojazdow);

        for (int j = 0; j < kolejki[i]->liczbaPojazdow; j++) {
            pojazd_t pojazd = kolejki[i]->pojazdy[j];

            fprintf(plik, "%d %d %d %d\n",
                pojazd.id,
                pojazd.krokPojawienia,
                pojazd.etap,
                pojazd.kierunek
            );
        }
    }

    fprintf(plik, "%d\n", skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu);

    for (int i = 0; i < skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu; i++) {
        pojazd_t pojazd = skrzyzowanie->pojazdyNaSkrzyzowaniu[i];

        fprintf(plik, "%d %d %d %d\n",
            pojazd.id,
            pojazd.krokPojawienia,
            pojazd.etap,
            pojazd.kierunek
        );
    }

    fprintf(plik, "%d %d %d %d\n",
        skrzyzowanie->maksymalnaKolejkaPolnoc,
        skrzyzowanie->maksymalnaKolejkaPoludnie,
        skrzyzowanie->maksymalnaKolejkaWschod,
        skrzyzowanie->maksymalnaKolejkaZachod
    );

    fclose(plik);
    return 1;
}

int wczytajPojazd(FILE* plik, pojazd_t* pojazd){
    int etap;
    int kierunek;

    if (fscanf(plik, "%d %d %d %d",
        &pojazd->id,
        &pojazd->krokPojawienia,
        &etap,
        &kierunek) != 4) {
        return 0;
    }

    if (etap < W_KOLEJCE || etap > PO_DRUGIEJ_STRONIE ||
        kierunek < POLNOC || kierunek > ZACHOD) {
        return 0;
    }

    pojazd->etap = (etap_przejazdu_t)etap;
    pojazd->kierunek = (kierunek_t)kierunek;

    return 1;
}

int wczytajKolejke(FILE* plik, kolejka_t* kolejka){
    int liczba;

    if (fscanf(plik, "%d", &liczba) != 1 || liczba < 0) {
        return 0;
    }

    free(kolejka->pojazdy);
    kolejka->pojazdy = NULL;
    kolejka->liczbaPojazdow = 0;
    kolejka->pojemnosc = 0;

    if (liczba > 0) {
        kolejka->pojazdy = (pojazd_t*)malloc(liczba * sizeof(pojazd_t));

        if (kolejka->pojazdy == NULL) {
            return 0;
        }

        kolejka->pojemnosc = liczba;

        for (int i = 0; i < liczba; i++) {
            if (!wczytajPojazd(plik, &kolejka->pojazdy[i])) {
                free(kolejka->pojazdy);
                kolejka->pojazdy = NULL;
                kolejka->pojemnosc = 0;
                return 0;
            }

            kolejka->liczbaPojazdow++;
        }
    }

    return 1;
}

int wczytajStan(skrzyzowanie_t* skrzyzowanie, lista_zdarzen_t* lista_zdarzen) {
    FILE* plik = fopen("zapis.txt", "r");

    if (plik == NULL) {
        return 0;
    }

    int faza;
    int indeksZdarzenia;

    if (fscanf(plik, "%d %d %d %d %d %d %d %d %d %d %d",
        &skrzyzowanie->aktualnyKrok,
        &faza,
        &skrzyzowanie->sygnalizacja.licznik,
        &skrzyzowanie->liczbaObsluzonych,
        &skrzyzowanie->obsluzonePolnoc,
        &skrzyzowanie->obsluzonePoludnie,
        &skrzyzowanie->obsluzoneWschod,
        &skrzyzowanie->obsluzoneZachod,
        &skrzyzowanie->sumaCzasuOczekiwania,
        &indeksZdarzenia,
        &skrzyzowanie->sygnalizacja.czasTrwaniaFazy) != 11) {
        fclose(plik);
        return 0;
    }

    if (faza < FAZA_POLNOC_POLUDNIE || faza > FAZA_WSCHOD_ZACHOD ||
        indeksZdarzenia < 0 || indeksZdarzenia > lista_zdarzen->liczbaZdarzen ||
        skrzyzowanie->sygnalizacja.czasTrwaniaFazy <= 0) {
        fclose(plik);
        return 0;
    }

    skrzyzowanie->sygnalizacja.aktualnaFaza = (faza_t)faza;
    lista_zdarzen->indeks = indeksZdarzenia;

    kolejka_t* kolejki[4] = {
        &skrzyzowanie->polnoc,
        &skrzyzowanie->poludnie,
        &skrzyzowanie->wschod,
        &skrzyzowanie->zachod
    };

    for (int i = 0; i < 4; i++) {
        if (!wczytajKolejke(plik, kolejki[i])) {
            fclose(plik);
            return 0;
        }
    }

    int liczbaPojazdow;

    if (fscanf(plik, "%d", &liczbaPojazdow) != 1 || liczbaPojazdow < 0) {
        fclose(plik);
        return 0;
    }

    free(skrzyzowanie->pojazdyNaSkrzyzowaniu);
    skrzyzowanie->pojazdyNaSkrzyzowaniu = NULL;
    skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu = 0;
    skrzyzowanie->pojemnoscPojazdowNaSkrzyzowaniu = 0;

    if (liczbaPojazdow > 0) {
        skrzyzowanie->pojazdyNaSkrzyzowaniu =
            (pojazd_t*)malloc(liczbaPojazdow * sizeof(pojazd_t));

        if (skrzyzowanie->pojazdyNaSkrzyzowaniu == NULL) {
            fclose(plik);
            return 0;
        }

        skrzyzowanie->pojemnoscPojazdowNaSkrzyzowaniu = liczbaPojazdow;

        for (int i = 0; i < liczbaPojazdow; i++) {
            if (!wczytajPojazd(plik, &skrzyzowanie->pojazdyNaSkrzyzowaniu[i])) {
                fclose(plik);
                return 0;
            }

            skrzyzowanie->liczbaPojazdowNaSkrzyzowaniu++;
        }
    }

    if (fscanf(plik, "%d %d %d %d",
        &skrzyzowanie->maksymalnaKolejkaPolnoc,
        &skrzyzowanie->maksymalnaKolejkaPoludnie,
        &skrzyzowanie->maksymalnaKolejkaWschod,
        &skrzyzowanie->maksymalnaKolejkaZachod) != 4) {
        fclose(plik);
        return 0;
    }

    fclose(plik);
    return 1;
}