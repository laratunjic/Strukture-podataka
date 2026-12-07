#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct direktorij {
    char ime[50];
    struct direktorij* roditelj;
    struct direktorij* djeca;
    struct direktorij* sljedeci;
} DIREKTORIJ;

DIREKTORIJ* newdirectory(char ime[], DIREKTORIJ* roditelj) {

    DIREKTORIJ* novi;

    novi = malloc(sizeof(DIREKTORIJ));

    if (novi == NULL)
        return NULL;

    strcpy(novi->ime, ime);
    novi->roditelj = roditelj;
    novi->djeca = NULL;
    novi->sljedeci = NULL;

    return novi;
}

int main() {
    DIREKTORIJ* root, * curr, * p, * novi;
    char ime[50];
    int izbor;

    root = newdirectory("ROOT", NULL);
    curr = root;

    do {
        printf("\nTrenutni direktorij: %s\n", curr->ime);

        printf("\n1 - md");
        printf("\n2 - cd dir");
        printf("\n3 - cd..");
        printf("\n4 - dir");
        printf("\n5 - izlaz");
        printf("\nOdabir: ");

        scanf("%d", &izbor);

        switch (izbor) {

        case 1:
            printf("Ime novog direktorija: ");
            scanf("%49s", ime);

            novi = newdirectory(ime, curr);

            if (novi == NULL)
                break;

            novi->sljedeci = curr->djeca;
            curr->djeca = novi;

            break;

        case 2:
            printf("Ime direktorija: ");
            scanf("%49s", ime);

            p = curr->djeca;

            while (p != NULL && strcmp(p->ime, ime) != 0)
                p = p->sljedeci;

            if (p == NULL)
                printf("Direktorij ne postoji!\n");
            else
                curr = p;

            break;

        case 3:
            if (curr->roditelj != NULL)
                curr = curr->roditelj;
            else
                printf("Vec si u ROOT direktoriju!\n");

            break;

        case 4:
            p = curr->djeca;

            if (p == NULL)
                printf("Direktorij je prazan.\n");

            while (p != NULL) {
                printf("%s\n", p->ime);
                p = p->sljedeci;
            }

            break;

        case 5:
            printf("Izlaz iz programa.\n");
            break;

        default:
            printf("Neispravan odabir!\n");
        }

    } while (izbor != 5);

    return 0;
}