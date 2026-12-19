#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct cvor {
    int broj;
    struct cvor* lijevo;
    struct cvor* desno;
} CVOR;

CVOR* insert(CVOR* korijen, int broj) {
    if (korijen == NULL) {
        CVOR* novi = malloc(sizeof(CVOR));

        novi->broj = broj;
        novi->lijevo = NULL;
        novi->desno = NULL;

        return novi;
    }

    if (broj > korijen->broj)
        korijen->lijevo = insert(korijen->lijevo, broj);
    else
        korijen->desno = insert(korijen->desno, broj);

    return korijen;
}

int replace(CVOR* korijen) {
    if (korijen == NULL)
        return 0;

    int stari = korijen->broj;

    int lijevi = replace(korijen->lijevo);
    int desni = replace(korijen->desno);

    korijen->broj = lijevi + desni;

    return stari + lijevi + desni;
}


void inorder(CVOR* korijen, FILE* dat) {
    if (korijen == NULL)
        return;

    inorder(korijen->lijevo, dat);
    fprintf(dat, "%d ", korijen->broj);
    inorder(korijen->desno, dat);
}

int main() {
    CVOR* korijen = NULL;
    int broj;

    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        broj = rand() % 81 + 10;
        korijen = insert(korijen, broj);
    }

    FILE* dat = fopen("brojevi.txt", "w");

    if (dat == NULL) {
        printf("Greska pri otvaranju datoteke!");
        return 1;
    }

    inorder(korijen, dat);

    fprintf(dat, "\n");

    replace(korijen);

    inorder(korijen, dat);

    fclose(dat);

    return 0;
}