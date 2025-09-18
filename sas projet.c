#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct mot {
    char m[50];
    int occ;
    int nbp;
    int pos[200];
};

struct mot dico[500];
int nbm = 0;
int tot = 0;

void netto(char *s) {
    int j = 0;
    for (int i = 0; s[i]; i++) {
        if ((s[i] >= 'a' && s[i] <= 'z') ||
            (s[i] >= 'A' && s[i] <= 'Z') ||
            (s[i] >= '0' && s[i] <= '9')) {
            s[j++] = tolower((unsigned char)s[i]);
        }
    }
    s[j] = '\0';
}

void analy(char *txt) {
    char *tok = strtok(txt, " \t\n");
    while (tok) {
        netto(tok);
        if (strlen(tok) > 0) {
            tot++;
            int f = -1;
            for (int i = 0; i < nbm; i++) {
                if (strcmp(dico[i].m, tok) == 0) {
                    f = i;
                    break;
                }
            }
            if (f >= 0) {
                dico[f].occ++;
                dico[f].pos[dico[f].nbp++] = tot;
            } else {
                strcpy(dico[nbm].m, tok);
                dico[nbm].occ = 1;
                dico[nbm].nbp = 0;
                dico[nbm].pos[dico[nbm].nbp++] = tot;
                nbm++;
            }
        }
        tok = strtok(NULL, " \t\n");
    }
}

void affic() {
    struct mot tmp[500];
    for (int i = 0; i < nbm; i++) tmp[i] = dico[i];

    for (int i = 0; i < nbm - 1; i++) {
        for (int j = i + 1; j < nbm; j++) {
            if (tmp[j].occ > tmp[i].occ ||
               (tmp[j].occ == tmp[i].occ && strcmp(tmp[j].m, tmp[i].m) < 0)) {
                struct mot t = tmp[i];
                tmp[i] = tmp[j];
                tmp[j] = t;
            }
        }
    }

    for (int i = 0; i < nbm; i++) {
        printf("%-15s o:%2d pos:", tmp[i].m, tmp[i].occ);
        for (int j = 0; j < tmp[i].nbp; j++) printf("%d ", tmp[i].pos[j]);
        printf("\n");
    }

    printf("\n--- resume ---\n");
    printf("total mots : %d\n", tot);
    printf("mots differents : %d\n", nbm);
    if (nbm > 0) printf("mot le plus frequent : %s (%d)\n", tmp[0].m, tmp[0].occ);
}

void rech(char *m) {
    netto(m);
    for (int i = 0; i < nbm; i++) {
        if (strcmp(dico[i].m, m) == 0) {
            printf("trouve : %s o:%d pos:", dico[i].m, dico[i].occ);
            for (int j = 0; j < dico[i].nbp; j++) printf("%d ", dico[i].pos[j]);
            printf("\n");
            return;
        }
    }
    printf("mot non trouve\n");
}

int palin(char *m) {
    int i = 0, j = strlen(m) - 1;
    while (i < j) if (m[i++] != m[j--]) return 0;
    return 1;
}

int anagr(char *a, char *b) {
    if (strlen(a) != strlen(b)) return 0;
    int c[256] = {0};
    for (int i = 0; a[i]; i++) {
        c[(unsigned char)a[i]]++;
        c[(unsigned char)b[i]]--;
    }
    for (int i = 0; i < 256; i++) if (c[i] != 0) return 0;
    return 1;
}

void stats() {
    printf("total mots : %d\n", tot);
    printf("mots differents : %d\n", nbm);
}

int main() {
    char txt[2000];
    char ch[10];
    char m1[50], m2[50];

    printf("entrez un texte :\n");
    fgets(txt, sizeof(txt), stdin);
    analy(txt);

    while (1) {
        printf("\n--- menu ---\n");
        printf("1) afficher dictionnaire\n");
        printf("2) rechercher un mot\n");
        printf("3) tester palindrome\n");
        printf("4) tester anagramme\n");
        printf("5) statistiques\n");
        printf("0) quitter\n");
        printf("choix : ");
        fgets(ch, sizeof(ch), stdin);

        switch (ch[0]) {

            case '1':
                affic();
                break;

            case '2':
                printf("mot ? ");
                fgets(m1, sizeof(m1), stdin);
                rech(m1);
                break;

            case '3':
                printf("mot ? ");
                fgets(m1, sizeof(m1), stdin);
                netto(m1);
                if (palin(m1)) 
                    printf("oui, palindrome\n");
                else 
                    printf("non\n");
                break;

            case '4':
                printf("mot 1 ? ");
                fgets(m1, sizeof(m1), stdin);
                netto(m1);
                printf("mot 2 ? ");
                fgets(m2, sizeof(m2), stdin);
                netto(m2);
                if (anagr(m1, m2)) 
                    printf("oui, anagrammes\n");
                else 
                    printf("non\n");
                break;

            case '5':
                stats();
                break;

            case '0':
                printf("bye !\n");
                return 0;

            default:
                printf("choix invalide\n");
                break;
        }
    }
}
