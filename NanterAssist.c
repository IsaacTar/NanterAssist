#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LIGNE 1024
#define MAX_LIGNES 10000
#define MAX_INFOS 200
#define MAX_LIEUX 50

// ---------------------- Fonctions utilitaires ----------------------
void mettre_minuscule(char *s) {
    for (; *s; s++) *s = tolower((unsigned char)*s);
}

// Vérifie si un mot est dans une ligne
int mot_dans_ligne(const char *mot, const char *ligne) {
    char ligne_copy[MAX_LIGNE];
    strcpy(ligne_copy, ligne);
    mettre_minuscule(ligne_copy);

    char mot_copy[100];
    strcpy(mot_copy, mot);
    mettre_minuscule(mot_copy);

    char *token = strtok(ligne_copy, " \t\n.,;:!?()");
    while (token != NULL) {
        if (strcmp(token, mot_copy) == 0) return 1;
        token = strtok(NULL, " \t\n.,;:!?()");
    }
    return 0;
}

// ---------------------- Gestion du fichier ----------------------
void charger_fichier(const char *nom_fichier, char **lignes, int *nb_lignes) {
    FILE *f = fopen(nom_fichier, "r");
    if (!f) {
        printf("Erreur ouverture fichier %s\n", nom_fichier);
        exit(1);
    }

    char buffer[MAX_LIGNE];
    *nb_lignes = 0;
    while (fgets(buffer, sizeof(buffer), f) != NULL && *nb_lignes < MAX_LIGNES) {
        lignes[*nb_lignes] = strdup(buffer);
        (*nb_lignes)++;
    }

    fclose(f);
}

// ---------------------- Extraction lignes pertinentes ----------------------
void extraire_infos_utiles(const char *question, char **lignes, int nb_lignes,
                           char **infos_utiles, int *nb_infos) {
    char question_copy[MAX_LIGNE];
    strcpy(question_copy, question);
    mettre_minuscule(question_copy);

    *nb_infos = 0;
    char *mot = strtok(question_copy, " \t\n.,;:!?()");
    
    int deja_pris[MAX_LIGNES] = {0};

    while (mot != NULL && *nb_infos < MAX_INFOS) {
        for (int i = 0; i < nb_lignes && *nb_infos < MAX_INFOS; i++) {
            if (!deja_pris[i] && mot_dans_ligne(mot, lignes[i])) {
                infos_utiles[*nb_infos] = lignes[i];
                (*nb_infos)++;
                deja_pris[i] = 1;
            }
        }
        mot = strtok(NULL, " \t\n.,;:!?()");
    }

    if (*nb_infos == 0) {
        for (int i = 0; i < nb_lignes && *nb_infos < MAX_INFOS; i++) {
            infos_utiles[*nb_infos] = lignes[i];
            (*nb_infos)++;
        }
    }
}

// ---------------------- Appel script Python ----------------------
void appeler_ia(const char *question, char **infos_utiles, int nb_infos) {
    char contexte[60000] = "";

    for (int i = 0; i < nb_infos; i++) {
        char ligne_safe[MAX_LIGNE];
        strcpy(ligne_safe, infos_utiles[i]);
        for (int j = 0; ligne_safe[j]; j++) {
            if (ligne_safe[j] == '"') ligne_safe[j] = '\'';
        }
        strcat(contexte, ligne_safe);
        strcat(contexte, "\n");
    }

    char cmd[70000];
    snprintf(cmd, sizeof(cmd), "python3 appel_ia.py \"%s\" \"%s\"",
             question, contexte);

    system(cmd);
}

// ---------------------- Graphe campus ----------------------
typedef struct {
    char nom[50];
    char voisins[10][50];
    int nb_voisins;
} Lieu;

Lieu campus[MAX_LIEUX];
int nb_lieux = 0;

void ajouter_lieu(const char *nom) {
    strcpy(campus[nb_lieux].nom, nom);
    campus[nb_lieux].nb_voisins = 0;
    nb_lieux++;
}

void ajouter_voisin(const char *nom1, const char *nom2) {
    for (int i = 0; i < nb_lieux; i++) {
        if (strcmp(campus[i].nom, nom1) == 0) {
            strcpy(campus[i].voisins[campus[i].nb_voisins], nom2);
            campus[i].nb_voisins++;
        }
    }
}

int trouve_chemin(int depart, int arrivee, int visites[], char chemin[][50], int *taille) {
    if (depart == arrivee) {
        strcpy(chemin[*taille], campus[depart].nom);
        (*taille)++;
        return 1;
    }
    visites[depart] = 1;
    strcpy(chemin[*taille], campus[depart].nom);
    (*taille)++;
    for (int i = 0; i < campus[depart].nb_voisins; i++) {
        int index_voisin = -1;
        for (int j = 0; j < nb_lieux; j++)
            if (strcmp(campus[j].nom, campus[depart].voisins[i]) == 0)
                index_voisin = j;
        if (index_voisin != -1 && !visites[index_voisin]) {
            if (trouve_chemin(index_voisin, arrivee, visites, chemin, taille)) return 1;
        }
    }
    (*taille)--;
    return 0;
}

void plus_court_chemin(const char *depart_nom, const char *arrivee_nom) {
    int start = -1, end = -1;
    for (int i = 0; i < nb_lieux; i++) {
        if (strcmp(campus[i].nom, depart_nom) == 0) start = i;
        if (strcmp(campus[i].nom, arrivee_nom) == 0) end = i;
    }
    if (start == -1 || end == -1) {
        printf("Lieu non trouvé.\n");
        return;
    }
    int visites[MAX_LIEUX] = {0};
    char chemin[MAX_LIEUX][50];
    int taille = 0;
    if (trouve_chemin(start, end, visites, chemin, &taille)) {
        printf("Plus court chemin de %s à %s : ", depart_nom, arrivee_nom);
        for (int i = 0; i < taille; i++) {
            printf("%s", chemin[i]);
            if (i < taille - 1) printf(" -> ");
        }
        printf("\n");
    } else {
        printf("Aucun chemin trouvé.\n");
    }
}

// ---------------------- Nouveau plan ASCII ----------------------
const char *plan_ascii = 
"+--------------------------------------------------------------------+\n"
"|                                                                    |________________\n"
"|               +------------+                  +--------------------------------+   |\n"
"|               |            |                  | Résidence universitaire        |   |\n"
"|               |  Ginouvès  |                  | Crous                          |   |\n"
"|               |            |                  +--------------------------------+   |\n"
"|               +------------+                                       ________________|\n"
"|                                Allée de la résidence universitaire|\n"
"| +------------+ +----------+  +------------------------------------|\n"
"| |Ephémère 3  | |  Rémond  |  | +----+  +--------++----+ +-------+  \n"
"| |            | |          |  | |Weber| |Terrasse||Maier||Milliat|  \n"
"| +------------+ +----------+  +-+----+  |Crous   |+----+-+-------+--------+\n"
"|      A         |  Grappin |            +--------+             |Ephémère 2|\n"
"|      l         |          | A+--------------------------------+    +----------------------------+\n"
"|      l         +----------+ l|     +---------+                | A  | +-------------+            |\n"
"|      é         | Zazzo    | l|     | Centre  |                | l  | |    BU       |            |\n"
"|                |          | é|     | Sportif |                | l  | |             |            |\n"
"|                +----------+ e| +-------------+                | é  | +-------------+            |\n"
"|      M         |Lefebvre  |  | |  Maison     |                | e  |                            |\n"
"|      u         |          | d| |  De         |                |    |-------------------------+  |\n"
"|      s         +----------+ e| |  L'étudiant |                | b  |-----------------------+A|  |\n"
"|      é         | Rouch    |  | +-------------+                | i  | +-------------+       |l|  |\n"
"|  +------------+|          |l'+--------------------------------+ b  | |   Resto.U   |       |l|  |\n"
"|  | La          +----------+ u       Allée des étudiants         l  | |   Crous     |       |é|  |\n"
"|  |contemporaine|  Ramnoux | n+--------------------------------+ i  | +-------------+       |e|  |\n"
"|  +------------+|          | i| +-------------+ +-------------+| o  | +-------------+       | |  |\n"
"+----------------+----------+ v| |  Veil       | |   Allais    || t  | |  Ricoeur    |       |a|  +----------+\n"
"|                             é| +-------------+ +-------------+| h  | |  Théatre    |       |r|  | Thibert  |\n"
"|                             r|                                | e  | +-------------+       |t|  +----------+\n"
"|                             s|--------------------------------| que+----------------------------+\n"
"|                             i|--------------------------------|__________________      Entrée\n"
"|                             t| +------++---------++---------++-------+ +-------+|     Noel Pons\n"
"|                             é| |Delbot||formation||Omnisport||Ephem 1| |Gymnase||\n"
"|                              | +------++---------++---------++-------+ +-------+|\n"
"|                              |                 rue de la folie                  |\n"
"|                              +--------------------------------------------------+\n";

void afficher_plan() {
    printf("%s\n", plan_ascii);
}

// ---------------------- Traitement question ----------------------
void traiter_question(const char *question, char **lignes, int nb_lignes) {
    // Tout ce qui contient "->" est traité comme itinéraire
    if (strchr(question, '-') && strchr(question, '>')) {
        char depart[50], arrivee[50];
        if (sscanf(question, " %49s -> %49s", depart, arrivee) == 2) {
            for (char *p = depart; *p; p++) *p = toupper(*p);
            for (char *p = arrivee; *p; p++) *p = toupper(*p);

            plus_court_chemin(depart, arrivee);
            return; // Ne passe pas par l'IA
        }
    }

    // Si l'utilisateur écrit "afficher plan"
    if (strcasecmp(question, "afficher plan") == 0) {
        afficher_plan();
        return;
    }

    // Sinon, c'est une question générale -> IA
    char *infos_utiles[MAX_INFOS];
    int nb_infos;
    extraire_infos_utiles(question, lignes, nb_lignes, infos_utiles, &nb_infos);
    appeler_ia(question, infos_utiles, nb_infos);
}

// ---------------------- Programme principal ----------------------
int main() {
    char *lignes[MAX_LIGNES];
    int nb_lignes;
    char question[MAX_LIGNE];

    // Charger le corpus
    charger_fichier("corpus_de_nanterre.txt", lignes, &nb_lignes);
    printf("Corpus chargé : %d lignes.\n", nb_lignes);

    // Définir graphe campus
    ajouter_lieu("GINOUVES");
    ajouter_lieu("RESIDENCE_CROUS");
    ajouter_lieu("WEBER_MAIER");
    ajouter_lieu("MILLIAT");
    ajouter_lieu("EPHEMERE_3");
    ajouter_lieu("CENTRE_SPORTIF");
    ajouter_lieu("REMOND");
    ajouter_lieu("MAISON_ETUDIANT");
    ajouter_lieu("GRAPPIN");
    ajouter_lieu("ZAZZO");
    ajouter_lieu("LEFEBVRE");
    ajouter_lieu("ROUCH");
    ajouter_lieu("RAMNOUX");
    ajouter_lieu("VEIL");
    ajouter_lieu("ALLAIS");
    ajouter_lieu("DELBO");
    ajouter_lieu("FORMATION_CONT");
    ajouter_lieu("EPHEMERE_1");
    ajouter_lieu("OMNISPORT");
    ajouter_lieu("GYMNASE");

    // Connexions
    ajouter_voisin("GINOUVES", "WEBER_MAIER");
    ajouter_voisin("RESIDENCE_CROUS", "MILLIAT");
    ajouter_voisin("WEBER_MAIER", "REMOND");
    ajouter_voisin("MILLIAT", "MAISON_ETUDIANT");
    ajouter_voisin("REMOND", "GRAPPIN");
    ajouter_voisin("MAISON_ETUDIANT", "ZAZZO");
    ajouter_voisin("GRAPPIN", "LEFEBVRE");
    ajouter_voisin("ZAZZO", "ROUCH");
    ajouter_voisin("LEFEBVRE", "RAMNOUX");
    ajouter_voisin("EPHEMERE_3", "CENTRE_SPORTIF");
    ajouter_voisin("VEIL", "DELBO");
    ajouter_voisin("ALLAIS", "FORMATION_CONT");
    ajouter_voisin("DELBO", "EPHEMERE_1");
    ajouter_voisin("FORMATION_CONT", "OMNISPORT");
    ajouter_voisin("EPHEMERE_1", "GYMNASE");

    // ---- Instructions utilisateur ----
    printf("\nBienvenue ! Vous pouvez poser vos questions.\n");
    printf("  - Pour un itinéraire, utilisez le format : Depart -> Arrivee\n");
    printf("  - Pour afficher le plan ASCII du campus : tapez 'afficher plan'\n");
    printf("  - Pour quitter : tapez 'exit'\n");

    // ---- Boucle principale pour plusieurs questions ----
    while (1) {
        printf("\nPose ta question :\n> ");
        if (fgets(question, sizeof(question), stdin) == NULL) break;
        question[strcspn(question, "\n")] = 0;

        if (strcmp(question, "exit") == 0) break;

        traiter_question(question, lignes, nb_lignes);
    }

    // Libérer le corpus
    for (int i = 0; i < nb_lignes; i++) free(lignes[i]);

    return 0;
}
