#include <stdio.h>
#include <stdlib.h>

typedef struct cvor {
    int broj;
    struct cvor* lijevo;
    struct cvor* desno;
} CVOR;

CVOR* Novi(int broj) {
    CVOR* novi = (CVOR*)malloc(sizeof(CVOR));

    novi->broj = broj;
    novi->lijevo = NULL;
    novi->desno = NULL;

    return novi;
}

CVOR* Unos(CVOR* korijen, int broj) {
    if (korijen == NULL)
        return Novi(broj);

    if (broj < korijen->broj)
        korijen->lijevo = Unos(korijen->lijevo, broj);
    else if (broj > korijen->broj)
        korijen->desno = Unos(korijen->desno, broj);

    return korijen;
}


void Inorder(CVOR* korijen) {
    if (korijen != NULL) {
        Inorder(korijen->lijevo);
        printf("%d ", korijen->broj);
        Inorder(korijen->desno);
    }
}


void Preorder(CVOR* korijen) {
    if (korijen != NULL) {
        printf("%d ", korijen->broj);
        Preorder(korijen->lijevo);
        Preorder(korijen->desno);
    }
}


void Postorder(CVOR* korijen) {
    if (korijen != NULL) {
        Postorder(korijen->lijevo);
        Postorder(korijen->desno);
        printf("%d ", korijen->broj);
    }
}


void LevelOrder(CVOR* korijen) {
    if (korijen == NULL)
        return;

    CVOR* red[100];
    int pocetak = 0, kraj = 0;

    red[kraj++] = korijen;

    while (pocetak < kraj) {
        CVOR* tekuci = red[pocetak++];

        printf("%d ", tekuci->broj);

        if (tekuci->lijevo != NULL)
            red[kraj++] = tekuci->lijevo;

        if (tekuci->desno != NULL)
            red[kraj++] = tekuci->desno;
    }
}

CVOR* Trazi(CVOR* korijen, int broj) {
    if (korijen == NULL || korijen->broj == broj)
        return korijen;

    if (broj < korijen->broj)
        return Trazi(korijen->lijevo, broj);

    return Trazi(korijen->desno, broj);
}

CVOR* Brisi(CVOR* korijen, int broj) {
    if (korijen == NULL)
        return NULL;

    if (broj < korijen->broj)
        korijen->lijevo = Brisi(korijen->lijevo, broj);

    else if (broj > korijen->broj)
        korijen->desno = Brisi(korijen->desno, broj);

    else {
        if (korijen->lijevo == NULL) {
            CVOR* pom = korijen->desno;
            free(korijen);
            return pom;
        }

        if (korijen->desno == NULL) {
            CVOR* pom = korijen->lijevo;
            free(korijen);
            return pom;
        }

        CVOR* pom = korijen->desno;

        while (pom->lijevo != NULL)
            pom = pom->lijevo;

        korijen->broj = pom->broj;
        korijen->desno = Brisi(korijen->desno, pom->broj);
    }

    return korijen;
}

void BrisiStablo(CVOR* korijen) {
    if (korijen != NULL) {
        BrisiStablo(korijen->lijevo);
        BrisiStablo(korijen->desno);
        free(korijen);
    }
}

int main() {
    CVOR* korijen = NULL;
    CVOR* pom;
    int izbor, broj;

    do {
        printf("\n1. Unos elementa");
        printf("\n2. Inorder");
        printf("\n3. Preorder");
        printf("\n4. Postorder");
        printf("\n5. Level order");
        printf("\n6. Trazenje elementa");
        printf("\n7. Brisanje elementa");
        printf("\n0. Kraj");
        printf("\nIzbor: ");
        scanf("%d", &izbor);

        switch (izbor) {
        case 1:
            printf("Unesi broj: ");
            scanf("%d", &broj);
            korijen = Unos(korijen, broj);
            break;

        case 2:
            Inorder(korijen);
            break;

        case 3:
            Preorder(korijen);
            break;

        case 4:
            Postorder(korijen);
            break;

        case 5:
            LevelOrder(korijen);
            break;

        case 6:
            printf("Koji broj trazis: ");
            scanf("%d", &broj);

            pom = Trazi(korijen, broj);

            if (pom != NULL)
                printf("Element postoji.");
            else
                printf("Element ne postoji.");
            break;

        case 7:
            printf("Koji broj brises: ");
            scanf("%d", &broj);
            korijen = Brisi(korijen, broj);
            break;
        }

    } while (izbor != 0);

    BrisiStablo(korijen);

    return 0;
}