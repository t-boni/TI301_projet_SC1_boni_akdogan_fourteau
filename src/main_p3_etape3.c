/* main_p3_etape3.c : partie 3, étape 3 — l'outil d'analyse, réglé par la ligne de commande (cible CMake p3_etape_3) (fichier fourni vide, à compléter)
   usage : p3_etape_3 fichier colonne [nombre_de_classes [fichier_svg]]
   exemple : p3_etape_3 output/C1_arbres.csv cime 24 output/C1_cime.svg */

#include "statistiques.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // 1) Vérifier qu'on a au moins le fichier et la colonne
    if (argc < 3) {
        printf("Mode d'emploi : %s fichier.csv colonne [nb_classes] [fichier.svg]\n", argv[0]);
        printf("Exemple       : %s output/C1_arbres.csv cime 24 output/C1_cime.svg\n", argv[0]);
        return 1;
    }
    const char *fichier = argv[1];
    const char *colonne = argv[2];

    // 2) Arguments facultatifs, avec leurs valeurs par défaut
    int nb_classes = 20;
    if (argc >= 4) nb_classes = atoi(argv[3]);
    if (nb_classes <= 0) {
        printf("Nombre de classes invalide : %s\n", argv[3]);
        return 1;
    }

    const char *fichier_svg = "output/histogramme.svg";
    if (argc >= 5) fichier_svg = argv[4];

    // 3) Lire la colonne : readColumn renvoie un tableau alloué et écrit sa taille dans n
    int n = 0;
    double *v = readColumn(fichier, colonne, &n);
    if (v == NULL || n == 0) {
        printf("Impossible de lire la colonne \"%s\" dans %s\n", colonne, fichier);
        free(v);
        return 1;
    }

    // 4) Afficher le résumé
    displaySummary(v, n);

    // 5) Histogramme : computeHistogram remplit min et largeur grâce aux pointeurs
    double min, largeur;
    int *effectifs = computeHistogram(v, n, nb_classes, &min, &largeur);
    if (effectifs == NULL) {
        printf("Erreur lors du calcul de l'histogramme\n");
        free(v);
        return 1;
    }
    displayHistogram(effectifs, nb_classes, min, largeur);

    // 6) Dessin SVG, avec le nom de la colonne pour titre
    histoToSVG(effectifs, nb_classes, min, largeur, colonne, fichier_svg);
    printf("Histogramme enregistre dans %s\n", fichier_svg);

    // 7) Libérer la mémoire allouée par readColumn et computeHistogram
    free(effectifs);
    free(v);
    return 0;
}