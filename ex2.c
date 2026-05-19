#include <stdio.h>

#define N 8           // Avem 8 orase pe harta noastra
#define INF 1000000   // O valoare foarte mare care tine locul "infinitului"

// Aceasta functie cauta orasul nevizitat care este cel mai aproape de sursa
int minDistance(int dist[], int vizitat[]) {
    int min = INF;
    int min_index = -1;

    for (int i = 0; i < N; i++) {
        if (vizitat[i] == 0 && dist[i] < min) {
            min = dist[i];
            min_index = i;
        }
    }
    return min_index;
}

// Functie care afiseaza numele oraselor in ordinea corecta a drumului
void afiseazaDrum(int parinte[], int nod, char orase[][20]) {
    if (parinte[nod] == -1) {
        printf("%s", orase[nod]);
        return;
    }
    afiseazaDrum(parinte, parinte[nod], orase);
    printf(" -> %s", orase[nod]);
}

// Algoritmul principal Dijkstra
void dijkstra(int graf[N][N], int start, int final, char orase[][20]) {
    int dist[N];
    int vizitat[N];
    int parinte[N];

    for (int i = 0; i < N; i++) {
        dist[i] = INF;
        vizitat[i] = 0;
        parinte[i] = -1;
    }

    dist[start] = 0;

    for (int count = 0; count < N - 1; count++) {
        int u = minDistance(dist, vizitat);
        if (u == -1) break;

        vizitat[u] = 1;

        for (int v = 0; v < N; v++) {
            if (!vizitat[v] && graf[u][v] != 0 && dist[u] + graf[u][v] < dist[v]) {
                dist[v] = dist[u] + graf[u][v];
                parinte[v] = u;
            }
        }
    }

    printf("Ruta minima de la %s la %s este:\n", orase[start], orase[final]);
    if (dist[final] == INF) {
        printf("Nu exista ruta disponibila.\n");
    } else {
        afiseazaDrum(parinte, final, orase);
        printf("\nDistanta totala: %d km\n", dist[final]);
    }
    printf("--------------------------------------------------\n");
}

int main() {
    // Tabelul cu numele oraselor (indecsi: 0-7)
    char orase[N][20] = {
        "Timisoara",    // 0
        "Cluj-Napoca",  // 1
        "Sibiu",        // 2
        "Iasi",         // 3
        "Brasov",       // 4
        "Bucuresti",    // 5
        "Constanta",    // 6
        "Craiova"       // 7
    };

    /* MATRICEA  (Distante reale aprox. intre orase vecine)
       Index: 0:TM, 1:CJ, 2:SB, 3:IS, 4:BV, 5:B, 6:CT, 7:CV
    */
    int graf[N][N] = {
        // TM   CJ   SB   IS   BV    B   CT   CV
        {  0, 320, 270,   0,   0,   0,   0, 335}, // Timisoara (0)
        {320,   0, 175, 460,   0,   0,   0,   0}, // Cluj-Napoca (1)
        {270, 175,   0,   0, 140, 275,   0,   0}, // Sibiu (2)
        {  0, 460,   0,   0, 310, 390, 450,   0}, // Iasi (3)
        {  0,   0, 140, 310,   0, 165,   0,   0}, // Brasov (4)
        {  0,   0, 275, 390, 165,   0, 225, 230}, // Bucuresti (5)
        {  0,   0,   0, 450,   0, 225,   0,   0}, // Constanta (6)
        {335,   0,   0,   0,   0, 230,   0,   0}  // Craiova (7)
    };

    // Rularea testelor conform cerintei tale
    dijkstra(graf, 0, 6, orase); // Timisoara -> Constanta
    dijkstra(graf, 7, 3, orase); // Craiova -> Iasi
    dijkstra(graf, 6, 1, orase); // Constanta -> Cluj-Napoca

    return 0;
}