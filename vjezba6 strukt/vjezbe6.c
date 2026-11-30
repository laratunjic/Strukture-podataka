#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct artikl {
    char naziv[100];
    int kolicina;
    float cijena;
    struct artikl* next;
} ARTIKL;

typedef struct racun {
    char datum[11];
    ARTIKL* artikli;
    struct racun* next;
} RACUN;


void UnosArtikla(ARTIKL* head, char naziv[], int kol, float cijena) {

    ARTIKL* novi = (ARTIKL*)malloc(sizeof(ARTIKL));

    strcpy(novi->naziv, naziv);
    novi->kolicina = kol;
    novi->cijena = cijena;

    ARTIKL* p = head;

    while (p->next != NULL && strcmp(p->next->naziv, naziv) < 0) {
        p = p->next;
    }

    novi->next = p->next;
    p->next = novi;
}

void UnosRacuna(RACUN* head, RACUN* novi) {

    RACUN* p = head;

    while (p->next != NULL && strcmp(p->next->datum, novi->datum) < 0) {
        p = p->next;
    }

    novi->next = p->next;
    p->next = novi;
}


void Ucitaj(RACUN* head) {

    FILE* f = fopen("racuni.txt", "r");

    if (f == NULL) {
        printf("Greska pri otvaranju datoteke!");
        return;
    }

    char ime[100];
    char red[200];

    while (fgets(ime, sizeof(ime), f) != NULL) {

        ime[strcspn(ime, "\n")] = '\0';

        FILE* rac = fopen(ime, "r");

        if (rac == NULL)
            continue;

        RACUN* novi = (RACUN*)malloc(sizeof(RACUN));

        novi->next = NULL;

       
        novi->artikli = (ARTIKL*)malloc(sizeof(ARTIKL));
        novi->artikli->next = NULL;

        if (fgets(novi->datum, sizeof(novi->datum), rac) == NULL) {
            free(novi->artikli);
            free(novi);
            fclose(rac);
            continue;
        }

        novi->datum[strcspn(novi->datum, "\n")] = '\0';

        while (fgets(red, sizeof(red), rac) != NULL) {

            char naziv[100];
            int kol;
            float cijena;

            if (sscanf(red, " %99[^,], %d, %f", naziv, &kol, &cijena) == 3) {

                UnosArtikla(novi->artikli, naziv, kol, cijena);

            }
        }

        UnosRacuna(head, novi);

        fclose(rac);
    }

    fclose(f);
}

void Upit(RACUN* head) {

    char naziv[100];
    char od[11], do_[11];

    int ukupnaKolicina = 0;
    float ukupnaCijena = 0;

    printf("Unesi naziv artikla: ");
    scanf(" %99[^\n]", naziv);

    printf("Unesi pocetni datum: ");
    scanf("%10s", od);

    printf("Unesi zavrsni datum: ");
    scanf("%10s", do_);

    RACUN* r = head->next;

    while (r != NULL) {

        if (strcmp(r->datum, od) >= 0 && strcmp(r->datum, do_) <= 0) {

            ARTIKL* p = r->artikli->next;

            while (p != NULL) {

                if (strcmp(p->naziv, naziv) == 0) {
                    ukupnaKolicina += p->kolicina;
                    ukupnaCijena += p->kolicina * p->cijena;
                }

                p = p->next;
            }
        }

        r = r->next;
    }

    printf("\nUkupna kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno: %.2f eura\n", ukupnaCijena);
}


int main() {

    RACUN* head = (RACUN*)malloc(sizeof(RACUN));
    head->next = NULL;

    Ucitaj(head);

    Upit(head);

    return 0;
}