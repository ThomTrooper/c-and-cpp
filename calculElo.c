#include <stdio.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define NOVICE_K 40
#define EXPERT_K 20

// Fonction pour transformer une chaîne en minuscules
void toLowerCase(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Fonction de calcul du nouveau Elo
double calculElo(double eloJoueur, double eloAdversaire, double score, int novice) {
   
    // Définition du K en fonction du statut du joueur
    int K = novice ? NOVICE_K : EXPERT_K;
    
    // Calcul proba de victoire
    double scoreAttendue = 1 / (1 + pow(10, (eloAdversaire - eloJoueur) / 400));
    
    // Calcul du nouveau Elo
    double nouveauElo = eloJoueur + K * (score - scoreAttendue);
    
    return round(nouveauElo * 100.0) / 100.0;
}

// Fonction pour nettoyer le buffer stdin
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int main() {
    double eloJoueur = 0.0, eloAdversaire = 0.0, score = -1.0;
    char inputScore[20], inputNovice[10];
    int estNovice = -1;

    while (1) {
        printf("Entrez votre Elo actuel : ");
        if (scanf("%lf", &eloJoueur) != 1 || eloJoueur < 0) {
            printf("Entrée non valide. Veuillez entrer un nombre positif.\n");
            clearInputBuffer();
        } else {
            clearInputBuffer();
            break;
        }
    }

    while (1) {
        printf("Entrez l'Elo de l'adversaire : ");
        if (scanf("%lf", &eloAdversaire) != 1 || eloAdversaire < 0) {
            printf("Entrée non valide. Veuillez entrer un nombre positif.\n");
            clearInputBuffer();
        } else {
            clearInputBuffer();
            break;
        }
    }

    while (1) {
        printf("Entrez le score de la partie (victoire/nul/defaite) : ");
        if (scanf("%19s", inputScore) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        toLowerCase(inputScore);

        if (strcmp(inputScore, "victoire") == 0) {
            score = 1.0;
            break;
        } else if (strcmp(inputScore, "nul") == 0) {
            score = 0.5;
            break;
        } else if (strcmp(inputScore, "defaite") == 0) {
            score = 0.0;
            break;
        } else {
            printf("Score non valide. Choisissez victoire, nul ou defaite.\n");
        }
    }

    while (1) {
        printf("Etes-vous novice ? (oui/non) : ");
        if (scanf("%9s", inputNovice) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        toLowerCase(inputNovice);

        if (strcmp(inputNovice, "oui") == 0) {
            estNovice = 1;
            break;
        } else if (strcmp(inputNovice, "non") == 0) {
            estNovice = 0;
            break;
        } else {
            printf("Réponse non valide. Choisissez oui ou non.\n");
        }
    }

    double nouveauElo = calculElo(eloJoueur, eloAdversaire, score, estNovice);
    printf("Votre nouveau Elo est : %.2f\n", nouveauElo);

    return 0;
}