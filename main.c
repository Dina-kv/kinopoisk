#include <stdio.h>
#include <stdlib.h>
#include "movie.h"

int main() {
    Film* filmy = NULL;
    int kolichestvo = 0;
    const char* imya_fayla = "database.txt";
    zagruzit_iz_fayla(imya_fayla, &filmy, &kolichestvo);

    int vybor;
    while (1) {
        printf("\n=== КИНОПОИСК  ===\n");
        printf("1. Вывести все фильмы\n");
        printf("2. Добавить фильм\n");
        printf("3. Удалить фильм\n");
        printf("4. Редактировать фильм\n");
        printf("5. Поиск\n");
        printf("0. Выход\n");
        printf("Введите номер действия: ");
        if (scanf("%d", &vybor) != 1) {
            printf("Ошибка ввода! Введите число.\n");
            while(getchar() != '\n');
            continue;
        }

        switch (vybor) {
            case 1: vyvesti_filmy(filmy, kolichestvo); break;
            case 2: dobavit_film(&filmy, &kolichestvo); break;
            case 3: udalit_film(&filmy, &kolichestvo); break;
            case 4: redaktirovat_film(filmy, kolichestvo); break;
            case 5: poisk_filmov(filmy, kolichestvo); break;
            case 0:
                sohranit_v_fayl(imya_fayla, filmy, kolichestvo);
                free(filmy);
                printf("Данные сохранены. Выход...\n");
                return 0;
            default:
                printf("Неверный пункт меню. Попробуйте снова.\n");
        }
    }
    return 0;
}
