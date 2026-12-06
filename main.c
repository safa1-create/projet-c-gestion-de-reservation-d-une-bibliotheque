
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define FICHIER_SALLES "tarifs.txt"
#define FICHIER_RESERVATIONS "reservations.txt"

typedef enum {
    CONFIRMEE,
    ANNULEE,
    TERMINEE
} Statut;

typedef struct {
    char nom[50];
    int capacite;
    float tarif_horaire;
    char equipements[150];
} Salle;

typedef struct {
    int id;
    char nom_client[50];
    char salle[50];
    char date[11];
    char heure_debut[6];
    char heure_fin[6];
    int nombre_personnes;
    float tarif;
    Statut statut;
} Reservation;


typedef struct CelluleSalle {
    Salle salle;
    struct CelluleSalle *suivant;
} CelluleSalle;
typedef CelluleSalle* ListeSalles;


typedef struct CelluleReservation {
    Reservation reservation;
    struct CelluleReservation *suivant;
} CelluleReservation;
typedef CelluleReservation* ListeReservations;


typedef struct Operation {
    char description[150];
    struct Operation *suivant;
} Operation;
typedef struct {
    Operation *sommet;
} Pile;

int prochain_id = 1;


int lire_ligne(char *tampon, int taille) {
    if (fgets(tampon, taille, stdin) == NULL) {
        return 0;
    }
    tampon[strcspn(tampon, "\r\n")] = '\0';
    return 1;
}

int lire_entier(const char *message, int *valeur) {
    char ligne[64];
    char reste;

    while (1) {
        printf("%s", message);
        if (!lire_ligne(ligne, sizeof(ligne))) return 0;
        if (sscanf(ligne, "%d %c", valeur, &reste) == 1) return 1;
        printf("Saisie invalide : entrez un nombre entier.\n");
    }
}

int lire_reel(const char *message, float *valeur) {
    char ligne[64];
    char reste;

    while (1) {
        printf("%s", message);
        if (!lire_ligne(ligne, sizeof(ligne))) return 0;
        if (sscanf(ligne, "%f %c", valeur, &reste) == 1) return 1;
        printf("Saisie invalide : entrez un nombre.\n");
    }
}

int lire_texte(const char *message, char *dest, int taille) {
    char ligne[256];

    while (1) {
        printf("%s", message);
        if (!lire_ligne(ligne, sizeof(ligne))) return 0;

        if (ligne[0] == '\0') {
            printf("Ce champ est obligatoire.\n");
        } else if (strchr(ligne, '|') != NULL) {
            printf("Le caractere '|' est interdit.\n");
        } else if ((int)strlen(ligne) >= taille) {
            printf("Texte trop long (%d caracteres max).\n", taille - 1);
        } else {
            strcpy(dest, ligne);
            return 1;
        }
    }
}



void initialiser_pile(Pile *p) {
    p->sommet = NULL;
}

void empiler(Pile *p, char description[]) {
    Operation *nouveau = malloc(sizeof(Operation));

    if (nouveau == NULL) {
        printf("Erreur allocation memoire.\n");
        return;
    }

    strncpy(nouveau->description, description, sizeof(nouveau->description) - 1);
    nouveau->description[sizeof(nouveau->description) - 1] = '\0';
    nouveau->suivant = p->sommet;
    p->sommet = nouveau;
}

void afficher_historique(Pile p) {
    Operation *courant = p.sommet;

    printf("\n===== HISTORIQUE DES OPERATIONS =====\n");

    if (courant == NULL) {
        printf("Aucune operation.\n");
        return;
    }

    while (courant != NULL) {
        printf("- %s\n", courant->description);
        courant = courant->suivant;
    }
}



Salle* rechercher_salle(ListeSalles liste, char nom[]) {
    CelluleSalle *courant = liste;

    while (courant != NULL) {
        if (strcmp(courant->salle.nom, nom) == 0) {
            return &(courant->salle);
        }
        courant = courant->suivant;
    }
    return NULL;
}

void inserer_salle_fin(ListeSalles *liste, CelluleSalle *nouveau) {
    nouveau->suivant = NULL;

    if (*liste == NULL) {
        *liste = nouveau;
        return;
    }

    CelluleSalle *courant = *liste;
    while (courant->suivant != NULL) {
        courant = courant->suivant;
    }
    courant->suivant = nouveau;
}

void ajouter_salle(ListeSalles *liste) {
    Salle s;

    if (!lire_texte("Nom de la salle : ", s.nom, sizeof(s.nom))) return;

    if (rechercher_salle(*liste, s.nom) != NULL) {
        printf("Une salle portant ce nom existe deja.\n");
        return;
    }

    if (!lire_entier("Capacite : ", &s.capacite)) return;
    if (!lire_reel("Tarif horaire : ", &s.tarif_horaire)) return;
    if (!lire_texte("Equipements : ", s.equipements, sizeof(s.equipements))) return;

    if (s.capacite <= 0 || s.tarif_horaire < 0) {
        printf("Donnees invalides.\n");
        return;
    }

    CelluleSalle *nouveau = malloc(sizeof(CelluleSalle));
    if (nouveau == NULL) {
        printf("Erreur allocation memoire.\n");
        return;
    }

    nouveau->salle = s;
    inserer_salle_fin(liste, nouveau);

    printf("Salle ajoutee avec succes.\n");
}

void afficher_salles(ListeSalles liste) {
    CelluleSalle *courant = liste;

    printf("\n===== LISTE DES SALLES =====\n");

    if (courant == NULL) {
        printf("Aucune salle disponible.\n");
        return;
    }

    while (courant != NULL) {
        printf("\nNom : %s\n", courant->salle.nom);
        printf("Capacite : %d personnes\n", courant->salle.capacite);
        printf("Tarif horaire : %.2f DT\n", courant->salle.tarif_horaire);
        printf("Equipements : %s\n", courant->salle.equipements);
        courant = courant->suivant;
    }
}

int modifier_tarif(ListeSalles liste) {
    char nom[50];
    float nouveau_tarif;

    if (!lire_texte("Nom de la salle : ", nom, sizeof(nom))) return 0;

    Salle *s = rechercher_salle(liste, nom);
    if (s == NULL) {
        printf("Salle introuvable.\n");
        return 0;
    }

    if (!lire_reel("Nouveau tarif horaire : ", &nouveau_tarif)) return 0;

    if (nouveau_tarif < 0) {
        printf("Tarif invalide.\n");
        return 0;
    }

    s->tarif_horaire = nouveau_tarif;
    printf("Tarif mis a jour (les anciennes reservations gardent leur prix).\n");
    return 1;
}



int convertir_heure(char heure[]) {
    int h, m, n = 0;

    if (sscanf(heure, "%d:%d%n", &h, &m, &n) != 2 || heure[n] != '\0') {
        return -1;
    }

    if (h < 0 || h > 23 || m < 0 || m > 59) {
        return -1;
    }

    return h * 60 + m;
}

int date_valide(char date[]) {
    int a, m, j;

    if (strlen(date) != 10 || date[4] != '-' || date[7] != '-') return 0;
    if (sscanf(date, "%4d-%2d-%2d", &a, &m, &j) != 3) return 0;
    if (a < 2000 || a > 2100 || m < 1 || m > 12 || j < 1) return 0;

    int jours[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int bissextile = (a % 4 == 0 && a % 100 != 0) || (a % 400 == 0);
    int max_jours = jours[m - 1] + (m == 2 && bissextile);

    return j <= max_jours;
}


int verifier_capacite(Salle salle, int personnes) {
    return personnes > 0 && personnes <= salle.capacite;
}

int verifier_disponibilite(
    ListeReservations liste,
    char nom_salle[],
    char date[],
    int debut,
    int fin
) {
    CelluleReservation *courant = liste;

    while (courant != NULL) {
        Reservation r = courant->reservation;

        if (strcmp(r.salle, nom_salle) == 0 &&
            strcmp(r.date, date) == 0 &&
            r.statut != ANNULEE) {

            int ancien_debut = convertir_heure(r.heure_debut);
            int ancienne_fin = convertir_heure(r.heure_fin);


            if (debut < ancienne_fin && fin > ancien_debut) {
                return 0;
            }
        }
        courant = courant->suivant;
    }
    return 1;
}

float calculer_cout(float tarif, int debut, int fin) {
    float duree = (fin - debut) / 60.0;
    return tarif * duree;
}



void ajouter_reservation(ListeReservations *liste, Reservation r) {
    CelluleReservation *nouveau = malloc(sizeof(CelluleReservation));

    if (nouveau == NULL) {
        printf("Erreur allocation memoire.\n");
        return;
    }

    nouveau->reservation = r;
    nouveau->suivant = NULL;


    if (*liste == NULL) {
        *liste = nouveau;
        return;
    }

    CelluleReservation *courant = *liste;
    while (courant->suivant != NULL) {
        courant = courant->suivant;
    }
    courant->suivant = nouveau;
}

void generer_facture(Reservation r) {
    char nom_fichier[64];

    sprintf(nom_fichier, "facture_%d.txt", r.id);

    FILE *f = fopen(nom_fichier, "w");

    if (f == NULL) {
        printf("Erreur creation facture.\n");
        return;
    }

    int debut = convertir_heure(r.heure_debut);
    int fin = convertir_heure(r.heure_fin);

    fprintf(f, "========= FACTURE =========\n");
    fprintf(f, "Numero : %d\n", r.id);
    fprintf(f, "Client : %s\n", r.nom_client);
    fprintf(f, "Salle : %s\n", r.salle);
    fprintf(f, "Date : %s\n", r.date);
    fprintf(f, "Debut : %s\n", r.heure_debut);
    fprintf(f, "Fin : %s\n", r.heure_fin);
    fprintf(f, "Duree : %.2f heures\n", (fin - debut) / 60.0);
    fprintf(f, "Montant : %.2f DT\n", r.tarif);
    fprintf(f, "===========================\n");

    fclose(f);

    printf("Facture generee : %s\n", nom_fichier);
}

void saisir_reservation(
    ListeSalles salles,
    ListeReservations *reservations,
    Pile *historique
) {
    Reservation r;
    Salle *salle;
    char tampon[64];

    if (!lire_texte("\nNom du client : ", r.nom_client, sizeof(r.nom_client))) return;
    if (!lire_texte("Nom de la salle : ", r.salle, sizeof(r.salle))) return;

    salle = rechercher_salle(salles, r.salle);
    if (salle == NULL) {
        printf("Salle introuvable.\n");
        return;
    }

    if (!lire_texte("Date (AAAA-MM-JJ) : ", tampon, sizeof(r.date))) return;
    if (!date_valide(tampon)) {
        printf("Date invalide.\n");
        return;
    }
    strcpy(r.date, tampon);

    if (!lire_texte("Heure debut (HH:MM) : ", r.heure_debut, sizeof(r.heure_debut))) return;
    if (!lire_texte("Heure fin (HH:MM) : ", r.heure_fin, sizeof(r.heure_fin))) return;
    if (!lire_entier("Nombre de personnes : ", &r.nombre_personnes)) return;

    int debut = convertir_heure(r.heure_debut);
    int fin = convertir_heure(r.heure_fin);

    if (debut < 0 || fin < 0 || debut >= fin) {
        printf("Horaires invalides.\n");
        return;
    }

    if (!verifier_disponibilite(*reservations, r.salle, r.date, debut, fin)) {
        printf("La salle est deja reservee pendant cette periode.\n");
        return;
    }


    if (!verifier_capacite(*salle, r.nombre_personnes)) {
        printf("Capacite insuffisante (maximum %d personnes).\n", salle->capacite);
        return;
    }

    r.id = prochain_id++;
    r.tarif = calculer_cout(salle->tarif_horaire, debut, fin);
    r.statut = CONFIRMEE;

    ajouter_reservation(reservations, r);

    char message[150];
    snprintf(message, sizeof(message), "Reservation %d ajoutee pour %s", r.id, r.nom_client);
    empiler(historique, message);

    generer_facture(r);

    printf("\nReservation confirmee !\n");
    printf("Identifiant : %d\n", r.id);
    printf("Montant total : %.2f DT\n", r.tarif);
}

void afficher_reservations(ListeReservations liste) {
    CelluleReservation *courant = liste;

    printf("\n===== LISTE DES RESERVATIONS =====\n");

    if (courant == NULL) {
        printf("Aucune reservation.\n");
        return;
    }

    while (courant != NULL) {
        Reservation r = courant->reservation;

        printf("\nID : %d\n", r.id);
        printf("Client : %s\n", r.nom_client);
        printf("Salle : %s\n", r.salle);
        printf("Date : %s\n", r.date);
        printf("Horaire : %s - %s\n", r.heure_debut, r.heure_fin);
        printf("Personnes : %d\n", r.nombre_personnes);
        printf("Tarif : %.2f DT\n", r.tarif);

        if (r.statut == CONFIRMEE)      printf("Statut : CONFIRMEE\n");
        else if (r.statut == ANNULEE)   printf("Statut : ANNULEE\n");
        else                            printf("Statut : TERMINEE\n");

        courant = courant->suivant;
    }
}

int annuler_reservation(ListeReservations liste, int id, Pile *historique) {
    CelluleReservation *courant = liste;

    while (courant != NULL) {
        if (courant->reservation.id == id) {

            if (courant->reservation.statut != CONFIRMEE) {
                printf("Cette reservation n'est pas active.\n");
                return 0;
            }

            courant->reservation.statut = ANNULEE;

            char message[150];
            snprintf(message, sizeof(message), "Reservation %d annulee", id);
            empiler(historique, message);

            printf("Reservation annulee.\n");
            return 1;
        }
        courant = courant->suivant;
    }

    printf("Reservation introuvable.\n");
    return 0;
}



typedef struct {
    char nom[50];
    int nombre;
    float chiffre_affaires;
} StatSalle;

typedef struct {
    char mois[8];   /* AAAA-MM */
    int nombre;
} StatMois;

void statistiques(ListeSalles salles, ListeReservations reservations) {
    StatSalle stats[MAX];
    StatMois mois[MAX];
    int nb_salles = 0, nb_mois = 0;
    float total_general = 0;

    /* --- Chiffre d'affaires et nombre de reservations par salle --- */
    for (CelluleSalle *s = salles; s != NULL && nb_salles < MAX; s = s->suivant) {
        StatSalle st;
        strcpy(st.nom, s->salle.nom);
        st.nombre = 0;
        st.chiffre_affaires = 0;

        for (CelluleReservation *r = reservations; r != NULL; r = r->suivant) {
            if (strcmp(r->reservation.salle, s->salle.nom) == 0 &&
                r->reservation.statut != ANNULEE) {
                st.chiffre_affaires += r->reservation.tarif;
                st.nombre++;
            }
        }

        total_general += st.chiffre_affaires;
        stats[nb_salles++] = st;
    }

    printf("\n===== STATISTIQUES =====\n");

    printf("\n--- Chiffre d'affaires par salle ---\n");
    for (int i = 0; i < nb_salles; i++) {
        printf("%s : %.2f DT (%d reservation(s))\n",
               stats[i].nom, stats[i].chiffre_affaires, stats[i].nombre);
    }
    printf("Chiffre d'affaires total : %.2f DT\n", total_general);


    for (CelluleReservation *r = reservations; r != NULL; r = r->suivant) {
        if (r->reservation.statut == ANNULEE) continue;

        char cle[8];
        strncpy(cle, r->reservation.date, 7);
        cle[7] = '\0';

        int trouve = -1;
        for (int i = 0; i < nb_mois; i++) {
            if (strcmp(mois[i].mois, cle) == 0) { trouve = i; break; }
        }

        if (trouve >= 0) {
            mois[trouve].nombre++;
        } else if (nb_mois < MAX) {
            strcpy(mois[nb_mois].mois, cle);
            mois[nb_mois].nombre = 1;
            nb_mois++;
        }
    }

    /* tri chronologique */
    for (int i = 0; i < nb_mois - 1; i++)
        for (int j = 0; j < nb_mois - 1 - i; j++)
            if (strcmp(mois[j].mois, mois[j + 1].mois) > 0) {
                StatMois tmp = mois[j]; mois[j] = mois[j + 1]; mois[j + 1] = tmp;
            }

    printf("\n--- Reservations par mois ---\n");
    if (nb_mois == 0) printf("Aucune reservation.\n");
    for (int i = 0; i < nb_mois; i++) {
        printf("%s : %d reservation(s)\n", mois[i].mois, mois[i].nombre);
    }


    for (int i = 0; i < nb_salles - 1; i++)
        for (int j = 0; j < nb_salles - 1 - i; j++)
            if (stats[j].nombre < stats[j + 1].nombre) {
                StatSalle tmp = stats[j]; stats[j] = stats[j + 1]; stats[j + 1] = tmp;
            }

    printf("\n--- Salles les plus populaires ---\n");
    for (int i = 0; i < nb_salles; i++) {
        printf("%d. %s (%d reservation(s))\n", i + 1, stats[i].nom, stats[i].nombre);
    }
}



void sauvegarder_salles(ListeSalles liste) {
    FILE *f = fopen(FICHIER_SALLES, "w");
    if (f == NULL) return;

    for (CelluleSalle *c = liste; c != NULL; c = c->suivant) {
        Salle s = c->salle;
        fprintf(f, "%s|%d|%.2f|%s\n", s.nom, s.capacite, s.tarif_horaire, s.equipements);
    }

    fclose(f);
}

void charger_salles(ListeSalles *liste) {
    FILE *f = fopen(FICHIER_SALLES, "r");
    if (f == NULL) return;

    char ligne[400];

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        Salle s;
        s.equipements[0] = '\0';   /* equipements facultatifs dans le fichier */

        int n = sscanf(ligne, "%49[^|]|%d|%f|%149[^\r\n]",
                       s.nom, &s.capacite, &s.tarif_horaire, s.equipements);

        if (n < 3) continue;       /* ligne invalide : on l'ignore sans arreter le chargement */

        CelluleSalle *nouveau = malloc(sizeof(CelluleSalle));
        if (nouveau == NULL) break;

        nouveau->salle = s;
        inserer_salle_fin(liste, nouveau);
    }

    fclose(f);
}

void sauvegarder_reservations(ListeReservations liste) {
    FILE *f = fopen(FICHIER_RESERVATIONS, "w");
    if (f == NULL) return;

    for (CelluleReservation *c = liste; c != NULL; c = c->suivant) {
        Reservation r = c->reservation;

        fprintf(f, "%d|%s|%s|%s|%s|%s|%d|%.2f|%d\n",
                r.id, r.nom_client, r.salle, r.date,
                r.heure_debut, r.heure_fin,
                r.nombre_personnes, r.tarif, r.statut);
    }

    fclose(f);
}

void charger_reservations(ListeReservations *liste) {
    FILE *f = fopen(FICHIER_RESERVATIONS, "r");
    if (f == NULL) return;

    char ligne[400];

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        Reservation r;
        int statut;

        int n = sscanf(ligne,
            "%d|%49[^|]|%49[^|]|%10[^|]|%5[^|]|%5[^|]|%d|%f|%d",
            &r.id, r.nom_client, r.salle, r.date,
            r.heure_debut, r.heure_fin,
            &r.nombre_personnes, &r.tarif, &statut);

        if (n != 9) continue;

        r.statut = (Statut)statut;
        ajouter_reservation(liste, r);

        if (r.id >= prochain_id) {
            prochain_id = r.id + 1;
        }
    }

    fclose(f);
}



void liberer_salles(ListeSalles *liste) {
    CelluleSalle *courant = *liste;
    while (courant != NULL) {
        CelluleSalle *temp = courant;
        courant = courant->suivant;
        free(temp);
    }
    *liste = NULL;
}

void liberer_reservations(ListeReservations *liste) {
    CelluleReservation *courant = *liste;
    while (courant != NULL) {
        CelluleReservation *temp = courant;
        courant = courant->suivant;
        free(temp);
    }
    *liste = NULL;
}

void liberer_pile(Pile *p) {
    while (p->sommet != NULL) {
        Operation *temp = p->sommet;
        p->sommet = p->sommet->suivant;
        free(temp);
    }
}




int main() {
    ListeSalles salles = NULL;
    ListeReservations reservations = NULL;
    Pile historique;

    initialiser_pile(&historique);

    /* Chargement au demarrage */
    charger_salles(&salles);
    charger_reservations(&reservations);

    int choix = -1;
    int id;

    do {
        printf("\n\n");
        printf("====================================\n");
        printf("   GESTION DES RESERVATIONS DE SALLES\n");
        printf("====================================\n");
        printf("1. Ajouter une salle\n");
        printf("2. Afficher les salles\n");
        printf("3. Ajouter une reservation\n");
        printf("4. Afficher les reservations\n");
        printf("5. Annuler une reservation\n");
        printf("6. Afficher les statistiques\n");
        printf("7. Consulter l'historique\n");
        printf("8. Modifier le tarif d'une salle\n");
        printf("0. Quitter\n");

        if (!lire_entier("\nVotre choix : ", &choix)) {
            choix = 0;
        }

        switch (choix) {
            case 1:
                ajouter_salle(&salles);
                sauvegarder_salles(salles);
                break;

            case 2:
                afficher_salles(salles);
                break;

            case 3:
                saisir_reservation(salles, &reservations, &historique);
                sauvegarder_reservations(reservations);
                break;

            case 4:
                afficher_reservations(reservations);
                break;

            case 5:
                if (lire_entier("ID de la reservation : ", &id)) {
                    annuler_reservation(reservations, id, &historique);
                    sauvegarder_reservations(reservations);
                }
                break;

            case 6:
                statistiques(salles, reservations);
                break;

            case 7:
                afficher_historique(historique);
                break;

            case 8:
                if (modifier_tarif(salles)) {
                    sauvegarder_salles(salles);
                }
                break;

            case 0:
                sauvegarder_salles(salles);
                sauvegarder_reservations(reservations);
                printf("Fermeture du programme.\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);

    liberer_salles(&salles);
    liberer_reservations(&reservations);
    liberer_pile(&historique);

    return 0;
}
