/*
 * 1-topshiriq, 2-variant, 2-masala (pointerlar)
 * Eratosfen g'alviri: massiv elementlariga [] ishlatmasdan, faqat pointer
 * arifmetikasi *(p + i) bilan murojaat qilinadi ([] faqat e'lon qilishda).
 *
 * Kompilyatsiya: gcc -Wall -Wextra -o masala2 masala2.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10000

char tub[MAX + 1];                  /* [] faqat shu yerda - e'londa */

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

/* G'alvir. p - massiv boshiga pointer; tub sonlar soni *soni ga yoziladi
 * (natija pointer orqali qaytariladi). */
void galvir(char *p, int n, int *soni)
{
    int i, j;

    *p = 0;                         /* p[0] o'rniga *(p + 0) */
    *(p + 1) = 0;
    for (i = 2; i <= n; i++)
        *(p + i) = 1;

    for (i = 2; i * i <= n; i++)
        if (*(p + i))
            for (j = i * i; j <= n; j += i)
                *(p + j) = 0;

    *soni = 0;
    for (i = 2; i <= n; i++)
        if (*(p + i))
            (*soni)++;
}

void chiqar(const char *p, int n)
{
    int i, k = 0;
    for (i = 2; i <= n; i++) {
        if (*(p + i)) {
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
    char *p = tub;                  /* massiv nomi = birinchi element manzili */

    printf("N ni kiriting (2..%d): ", MAX);
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        printf("Xato: hech narsa kiritilmadi!\n");
        return 1;
    }
    *(buf + strcspn(buf, "\n")) = '\0';
    if (!butun_oqi(buf, &n)) {
        printf("Xato: butun son kiriting!\n");
        return 1;
    }
    if (n < 2 || n > MAX) {
        printf("Xato: N 2..%d oralig'ida bo'lishi kerak!\n", MAX);
        return 1;
    }

    galvir(p, n, &soni);

    /* Manzillar: char 1 bayt bo'lgani uchun p + i manzili i baytga siljiydi */
    printf("p       = %p  (tub[0] manzili)\n", (void *)p);
    printf("p + 1   = %p\n", (void *)(p + 1));
    printf("p + %-3d = %p  (tub[%d] manzili)\n", n, (void *)(p + n), n);
    printf("&soni   = %p  (lokal o'zgaruvchi, stekda)\n", (void *)&soni);

    printf("%d gacha bo'lgan tub sonlar:\n", n);
    chiqar(p, n);
    printf("Jami: %d ta tub son.\n", soni);
    return 0;
}
