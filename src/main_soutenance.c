#include <stdio.h>
#include <stdlib.h>
#include "arbre.h"
#include "arbres_utils.h"
#include "dessin.h"
#include "alea.h"
#include "queue.h"
#include "croissance.h"
#include "croissance_step.h"
#include "sauver_arbre.h"
#include "arbre_foret.h"
#include "croissance_lumiere.h"
#include "foret.h"
#include "sauver_foret.h"
#include "statistiques.h"

// B1 : faire pousser un arbre avec la graine et le nombre de saisons de l'enseignant
void demoPousse(int graine, int saisons)
{
    t_arbre a = createTree(0, 1, graine);

    printf("\n===== B1 : pousse, graine %d, %d saisons\n", graine, saisons);
    growTree(&a, saisons);
    displayTree(a);
    drawSvg(a.pied, "output/B1_arbre.svg");
    printf("dessin : output/B1_arbre.svg\n");
    freeBranches(a.pied);
}

// B2 : sauvegarder un arbre puis le relire pour verifier qu'il est identique
void demoSauvegarde(int graine, int saisons)
{
    t_arbre a = createTree(0, 1, graine);
    t_arbre b;

    printf("\n===== B2 : sauvegarde puis relecture, graine %d, %d saisons\n", graine, saisons);
    growTree(&a, saisons);
    saveTree(a, "output/B2_arbre.txt");
    b = readTree("output/B2_arbre.txt");
    printf("arbre sauvegarde :\n");
    displayTree(a);
    printf("arbre relu :\n");
    displayTree(b);
    printf("rameaux ecrits %d, rameaux relus %d\n", a.nb_rameaux, b.nb_rameaux);
    freeBranches(a.pied);
    freeBranches(b.pied);
}

// C1 : mesures recursives sur un arbre enregistre dans un fichier
void demoMesures(char *nom_fichier)
{
    t_arbre a = readTree(nom_fichier);

    printf("\n===== C1 : mesures recursives de %s\n", nom_fichier);
    printf("rameaux   : %d\n", countBranches(a.pied));
    printf("hauteur   : %d\n", computeHeight(a.pied));
    printf("cime      : %.3f\n", computeTop(a.pied));
    printf("xmin      : %.3f\n", computeXMin(a.pied));
    printf("xmax      : %.3f\n", computeXMax(a.pied));
    printf("extension : %.3f\n", computeXMax(a.pied) - computeXMin(a.pied));
    printf("bourgeons : %d\n", countBuds(a.pied));
    freeBranches(a.pied);
}

// C2 : faire pousser un arbre avec une lumiere constante
void demoPousseLumiere(int graine, int saisons, double lumiere)
{
    t_arbre_foret a = createForestTree(0, 0, 1, graine);

    printf("\n===== C2 : pousse avec la lumiere %.2f, graine %d, %d saisons\n", lumiere, graine, saisons);
    for (int s = 0; s < saisons; s++)
    {
        growSeason(&a, lumiere);
    }
    printf("rameaux %d, hauteur %d, cime %.3f, extension %.3f, bourgeons %d\n",
           a.step.arbre.nb_rameaux, a.hauteur, a.cime, a.xmax - a.xmin, a.nb_bourgeons);
    drawSvg(a.step.arbre.pied, "output/C2_arbre.svg");
    printf("dessin : output/C2_arbre.svg\n");
    freeForestTree(&a);
}

// affiche une partie des grilles d'occupation et de lumiere
void afficherGrilles(t_foret *f, int rangee_max, int col_min, int col_max)
{
    printf("occupation :\n");
    for (int r = rangee_max; r >= 0; r--)
    {
        printf("  rangee %2d :", r);
        for (int c = col_min; c <= col_max; c++)
        {
            printf(" %3d", f->occupation[r][c]);
        }
        printf("\n");
    }
    printf("lumiere :\n");
    for (int r = rangee_max; r >= 0; r--)
    {
        printf("  rangee %2d :", r);
        for (int c = col_min; c <= col_max; c++)
        {
            printf(" %8.5f", f->lumiere[r][c]);
        }
        printf("\n");
    }
}

// C3 : grilles de l'exemple du sujet (exemple1.txt seul, 10 colonnes, 8 rangees, A = 0,5)
void demoGrilles(void)
{
    t_foret f = createForest(1, 10, 8, 0.5, 20000);

    printf("\n===== C3 : grilles de data/exemple1.txt\n");
    f.arbres[0].step.arbre = readTree("data/exemple1.txt");
    f.arbres[0].step.bourgeons = createEmptyQueue();
    addTreeToGrid(&f, f.arbres[0].step.arbre.pied);
    computeLight(&f);
    afficherGrilles(&f, 4, 3, 5);
    printf("attendu (lumiere, colonnes 3 4 5) :\n");
    printf("  4 : 1 1 1 ; 3 : 1 0,5 0,5 ; 2 : 1 0,25 0,5 ; 1 : 1 0,03125 0,25 ; 0 : 0,25 0,015625 0,25\n");
    freeForest(&f);
}

// C4 : foret complete saison par saison, sauvegardee pour le Visualiseur
void demoForet(int K, int E, double A, int graine, int saisons)
{
    t_foret f = createForest(K, E, 160, A, 20000);

    printf("\n===== C4 : foret K = %d, E = %d, A = %.2f, graine %d, %d saisons\n", K, E, A, graine, saisons);
    plantForest(&f, graine, 0);
    for (int s = 1; s <= saisons; s++)
    {
        int total = 0;

        growForestSeason(&f);
        for (int k = 0; k < f.K; k++)
        {
            total += f.arbres[k].step.arbre.nb_rameaux;
        }
        printf("saison %2d : %6d rameaux dans la foret\n", f.saison, total);
    }
    for (int k = 0; k < f.K; k++)
    {
        printf("arbre %2d : %5d rameaux, hauteur %3d, cime %7.3f\n", k,
               f.arbres[k].step.arbre.nb_rameaux, f.arbres[k].hauteur, f.arbres[k].cime);
    }
    saveForest(&f, "output/C4_foret.txt");
    printf("fichier pour le Visualiseur : output/C4_foret.txt\n");
    freeForest(&f);
}

// G1 : histogramme d'une mesure des arbres d'une foret, et cas particuliers
void demoHistogramme(int K, int graine, int saisons, int nb_classes)
{
    t_foret f = createForest(K, 3, 160, 0.25, 20000);
    double *cimes = malloc(K * sizeof(double));
    double min, largeur;
    int *effectifs;

    printf("\n===== G1 : histogramme des cimes de %d arbres, %d classes\n", K, nb_classes);
    plantForest(&f, graine, 0);
    simulateForest(&f, saisons);
    for (int k = 0; k < K; k++)
    {
        cimes[k] = f.arbres[k].cime;
    }
    displaySummary(cimes, K);
    effectifs = computeHistogram(cimes, K, nb_classes, &min, &largeur);
    displayHistogram(effectifs, nb_classes, min, largeur);
    histoToSVG(effectifs, nb_classes, min, largeur, "cime", "output/G1_histo.svg");
    printf("image : output/G1_histo.svg\n");
    free(effectifs);
    free(cimes);
    freeForest(&f);

    // cas particulier : toutes les valeurs egales
    double egales[4] = {5, 5, 5, 5};
    printf("cas particulier, 4 valeurs egales :\n");
    effectifs = computeHistogram(egales, 4, 3, &min, &largeur);
    displayHistogram(effectifs, 3, min, largeur);
    free(effectifs);
}

int main(void)
{
    // on change les parametres donnes par l'enseignant
    // et on met en commentaire les demos qu'on ne montre pas
    demoPousse(3, 8);
    demoSauvegarde(5, 3);
    demoMesures("data/arbre_moyen.txt");
    demoPousseLumiere(1, 20, 0.5);
    demoGrilles();
    demoForet(24, 3, 0.25, 1, 32);
    demoHistogramme(50, 101, 32, 10);

    // C5 et G2 se montrent en ligne de commande, par exemple :
    // ./p3_etape_1 --K 50 --R 40 --identique --sortie output/C1
    // ./p3_etape_3 output/C1_arbres.csv cime 10 output/cime.svg

    return 0;
}