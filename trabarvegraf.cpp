#include <stdio.h>
#include <limits.h>

#define V 6

// Função para encontrar o vértice com menor distância
int menorDistancia(int dist[], int visitado[]) {
    int min = INT_MAX, indice;

    for (int v = 0; v < V; v++) {
        if (visitado[v] == 0 && dist[v] <= min) {
            min = dist[v];
            indice = v;
        }
    }

    return indice;
}

// Função que executa o algoritmo de Dijkstra
void dijkstra(int grafo[V][V], int origem, int destino) {

    int dist[V];
    int visitado[V];
    int anterior[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        visitado[i] = 0;
        anterior[i] = -1;
    }

    dist[origem] = 0;

    for (int count = 0; count < V - 1; count++) {

        int u = menorDistancia(dist, visitado);
        visitado[u] = 1;

        for (int v = 0; v < V; v++) {

            if (!visitado[v] &&
                grafo[u][v] &&
                dist[u] != INT_MAX &&
                dist[u] + grafo[u][v] < dist[v]) {

                dist[v] = dist[u] + grafo[u][v];
                anterior[v] = u;
            }
        }
    }

    // Mostrar caminho
    int caminho[V];
    int tam = 0;
    int atual = destino;

    while (atual != -1) {
        caminho[tam++] = atual;
        atual = anterior[atual];
    }

    printf("\nMenor caminho encontrado:\n");

    for (int i = tam - 1; i >= 0; i--) {
        printf("%d", caminho[i]);
        if (i != 0)
            printf(" -> ");
    }

    printf("\nDistancia total: %d km\n", dist[destino]);
}

int main() {
	//Matriz de a
    int grafo[V][V] = {
        {0, 2, 1, 0, 0, 0},
        {2, 0, 0, 3, 0, 4},
        {1, 0, 0, 2, 0, 0},
        {0, 3, 2, 0, 1, 0},
        {0, 0, 0, 1, 0, 2},
        {0, 4, 0, 0, 2, 0}
    };

    char *locais[V] = {
        "Universidade",
        "Shopping",
        "Terminal",
        "Hospital",
        "Supermercado",
        "Parque"
    };

    int origem, destino;

    printf("=================================\n");
    printf("   SISTEMA DE ROTAS URBANAS\n");
    printf("=================================\n\n");

    printf("Locais disponiveis:\n");

    for (int i = 0; i < V; i++) {
        printf("%d - %s\n", i, locais[i]);
    }

    printf("\nEscolha o numero do ponto de origem: ");
    scanf("%d", &origem);

    printf("Escolha o numero do ponto de destino: ");
    scanf("%d", &destino);

    dijkstra(grafo, origem, destino);

    return 0;
}

