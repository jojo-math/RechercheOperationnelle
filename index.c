#include <stdio.h>
#define N 7   // Nombre de sommets maximum (modifiable)

// Fonction pour calculer les degrés inférieur (entrant) et supérieur (sortant)
void calculerDegres(int A[N][N], int n) {
    int i, j;
    int degreEntrant[N] = {0}, degreSortant[N] = {0};

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (A[i][j] == 1) {
                degreSortant[i]++;  // arc partant de i vers j
                degreEntrant[j]++;  // arc arrivant sur j depuis i
            }
        }
    }

    printf("\nDegrés des sommets :\n");
    for (i = 0; i < n; i++) {
        printf("Sommet %d : Sortant = %d , Entrant = %d\n",
               i, degreSortant[i], degreEntrant[i]);
    }
}

// Algorithme de Warshall pour la fermeture transitive
void fermetureTransitive(int A[N][N], int n) {
    int i, j, k;
    int F[N][N];

    // Initialisation F = A
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            F[i][j] = A[i][j];

    // Algorithme de Warshall
    for (k = 0; k < n; k++)
        for (i = 0; i < n; i++)
            for (j = 0; j < n; j++)
                F[i][j] = F[i][j] || (F[i][k] && F[k][j]);

    // Affichage
    printf("\nMatrice de fermeture transitive :\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++)
            printf("%d ", F[i][j]);
        printf("\n");
    }
}

int main() {
    int n, i, j;
    int A[N][N];

    printf("Entrez le nombre de sommets (<= %d) : ", N);
    scanf("%d", &n);

    printf("Entrez la matrice d'adjacence (%d x %d) :\n", n, n);
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &A[i][j]);

    // Calcul des degrés
    calculerDegres(A, n);

    // Fermeture transitive
    fermetureTransitive(A, n);

    return 0;
}
