/*
 * 1-topshiriq, 2-variant, 1-masala (C asoslari)
 * Eratosfen g'alviri yordamida N gacha (2 <= N <= 10000) bo'lgan tub
 * sonlarni chiqarish va ularning sonini hisoblash.
 *
 * Kompilyatsiya: gcc -Wall -Wextra -o masala1 masala1.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10000

/* G'alvir: tub[i] == 1 bo'lsa, i tub son.
 * Massiv statik e'lon qilinadi (1-topshiriqda malloc ishlatilmaydi). */
char tub[MAX + 1];

/* Satrni butun songa aylantiradi. Muvaffaqiyatli bo'lsa 1. */
int butun_oqi(const char *satr, int *natija)
{
    char *oxiri;
    long v = strtol(satr, &oxiri, 10);
    if (oxiri == satr)
        return 0;
    while (*oxiri == ' ' || *oxiri == '\t')
        oxiri++;
    if (*oxiri != '\0')
        return 0;
    *natija = (int)v;
    return 1;
}

/* Eratosfen g'alviri. Tub sonlar sonini qaytaradi. */
int galvir(int n)
{
    int i, j, soni = 0;

    tub[0] = tub[1] = 0;                /* 0 va 1 tub emas */
    for (i = 2; i <= n; i++)
        tub[i] = 1;                     /* boshida hammasini tub deb olamiz */

    for (i = 2; i * i <= n; i++) {      /* sqrt(n) gacha yetarli */
        if (tub[i]) {
            /* i ning karralilarini i*i dan boshlab o'chiramiz:
             * kichikroq karralilarini kichikroq tub sonlar allaqachon o'chirgan */
            for (j = i * i; j <= n; j += i)
                tub[j] = 0;
        }
    }

    for (i = 2; i <= n; i++)
        if (tub[i])
            soni++;
    return soni;
}

/* Tub sonlarni har qatorda 10 tadan chiqaradi */
void chiqar(int n)
{
    int i, k = 0;
    for (i = 2; i <= n; i++) {
        if (tub[i]) {
            printf("%6d", i);
            if (++k % 10 == 0)
                printf("\n");
        }
    }
    if (k % 10 != 0)
        printf("\n");
}

int main(void)
{
    char buf[64];
    int n, soni;

    printf("N ni kiriting (2..%d): ", MAX);
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        printf("Xato: hech narsa kiritilmadi!\n");
        return 1;
    }
    buf[strcspn(buf, "\n")] = '\0';

    if (!butun_oqi(buf, &n)) {
        printf("Xato: butun son kiriting!\n");
        return 1;
    }
    if (n < 2 || n > MAX) {
        printf("Xato: N 2..%d oralig'ida bo'lishi kerak!\n", MAX);
        return 1;
    }

    soni = galvir(n);
    printf("%d gacha bo'lgan tub sonlar:\n", n);
    chiqar(n);
    printf("Jami: %d ta tub son.\n", soni);
    return 0;
}
