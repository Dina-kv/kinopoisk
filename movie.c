#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "movie.h"
void zagruzit_iz_fayla(const char* imya_fayla, Film** filmy, int* kolichestvo) {
    FILE* fayl = fopen(imya_fayla, "r");
    if (fayl == NULL) {
        return;
    }

    Film vrem_film;
    while (fscanf(fayl, "%99[^\n]\n%d\n%f\n", vrem_film.nazvanie, &vrem_film.god, &vrem_film.reiting) == 3) {
        *filmy = (Film*)realloc(*filmy, (*kolichestvo + 1) * sizeof(Film));
        if (*filmy == NULL) {
            printf("Ошибка выделения памяти!\n");
            exit(1);
        }
        (*filmy)[*kolichestvo] = vrem_film;
        (*kolichestvo)++;
    }
    fclose(fayl);
}

void sohranit_v_fayl(const char* imya_fayla, Film* filmy, int kolichestvo) {
    FILE* fayl = fopen(imya_fayla, "w");
    if (fayl == NULL) {
        printf("Ошибка отрытия файла для записи!\n");
        return;
    }
    for (int i = 0; i < kolichestvo; i++) {
        fprintf(fayl, "%s\n%d\n%f\n", filmy[i].nazvanie, filmy[i].god, filmy[i].reiting);
    }
    fclose(fayl);
}

void vyvesti_filmy(Film* filmy, int kolichestvo) {
    if (kolichestvo == 0) {
        printf("База данных пуста.\n");
        return;
    }
    printf("\n--- Список фильмов ---\n");
    for (int i = 0; i < kolichestvo; i++) {
        printf("%d. %s (Год: %d, Рейтинг: %.1f)\n", i + 1, filmy[i].nazvanie, filmy[i].god, filmy[i].reiting);
    }
    printf("----------------------\n");
}

void dobavit_film(Film** filmy, int* kolichestvo) {
    Film vrem_film;
    printf("Введите название фильма: ");
    getchar();
    fgets(vrem_film.nazvanie, DLINA_NAZVANIYA, stdin);
    vrem_film.nazvanie[strcspn(vrem_film.nazvanie, "\n")] = 0;
    printf("Введите год выпуска: ");
    scanf("%d", &vrem_film.god);
    printf("Введите рейтинг (н-р 8.5): ");
    scanf("%f", &vrem_film.reiting);

    *filmy = (Film*)realloc(*filmy, (*kolichestvo + 1) * sizeof(Film));
    (*filmy)[*kolichestvo] = vrem_film;
    (*kolichestvo)++;
    printf("Фильм успешно добавлен!\n");
}

void udalit_film(Film** filmy, int* kolichestvo) {
    if (*kolichestvo == 0) {
        printf("Удалять нечего.\n");
        return;
    }
    vyvesti_filmy(*filmy, *kolichestvo);
    int indeks;
    printf("Введите номер фильма для удаления: ");
    scanf("%d", &indeks);
    indeks--;

    if (indeks < 0 || indeks >= *kolichestvo) {
        printf("Неверный номер!\n");
        return;
    }

    for (int i = indeks; i < *kolichestvo - 1; i++) {
        (*filmy)[i] = (*filmy)[i + 1];
    }
    (*kolichestvo)--;
    *filmy = (Film*)realloc(*filmy, (*kolichestvo) * sizeof(Film));
    printf("Фильм удалён!\n");
}

void redaktirovat_film(Film* filmy, int kolichestvo) {
    if (kolichestvo == 0) {
        printf("База пуста.\n");
        return;
    }
    vyvesti_filmy(filmy, kolichestvo);
    int indeks;
    printf("Введите номер фильма для редактирования: ");
    scanf("%d", &indeks);
    indeks--;

    if (indeks < 0 || indeks >= kolichestvo) {
        printf("Неверный номер!\n");
        return;
    }

    printf("Введите новое название: ");
    getchar();
    fgets(filmy[indeks].nazvanie, DLINA_NAZVANIYA, stdin);
    filmy[indeks].nazvanie[strcspn(filmy[indeks].nazvanie, "\n")] = 0;

    printf("Введите новый год: ");
    scanf("%d", &filmy[indeks].god);
    printf("Введите новый рейтинг: ");
    scanf("%f", &filmy[indeks].reiting);
    printf("Фильм обновлён!\n");
}

void poisk_filmov(Film* filmy, int kolichestvo) {
    int min_god;
    float min_reiting;
    printf("Введите год выпуска: ");
    scanf("%d", &min_god);
    printf("Введите рейтинг: ");
    scanf("%f", &min_reiting);

    int naydeno = 0;
    printf("\n--- Резултаты поиска ---\n");
    for (int i = 0; i < kolichestvo; i++) {
        if (filmy[i].god >= min_god && filmy[i].reiting >= min_reiting) {
            printf("%s (Год: %d, Рейтинг: %.1f)\n", filmy[i].nazvanie, filmy[i].god, filmy[i].reiting);
            naydeno = 1;
        }
    }
    if (!naydeno) {
        printf("Ничего не найдено.\n");
    }
    printf("-------------------------\n");
}
