#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Estrutura Territorio: mesma do nível Novato */
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

/* Remove '\n' do final da string */
void limpa_newline(char *s) {
    size_t l = strlen(s);
    if (l && s[l-1] == '\n') s[l-1] = '\0';
}

/* Função para exibir o mapa */
void exibirMapa(const Territorio *mapa, int n) {
    printf("\nIdx | Nome                          | Cor       | Tropas\n");
    printf("----+-------------------------------+-----------+--------\n");
    for (int i = 0; i < n; ++i)
        printf("%3d | %-29s | %-9s | %6d\n", i+1, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
}

/* Compara strings ignorando maiúsculas/minúsculas */
int nomesIguaisIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        char ca = (*a >= 'A' && *a <= 'Z') ? *a + 32 : *a;
        char cb = (*b >= 'A' && *b <= 'Z') ? *b + 32 : *b;
        if (ca != cb) return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

/* Função de ataque entre dois territórios */
void atacar(Territorio *atq, Territorio *def) {
    int dadoA = (rand() % 6) + 1; // dado atacante (1 a 6)
    int dadoD = (rand() % 6) + 1; // dado defensor (1 a 6)
    printf("\nAtaque: %s (%s, %d) -> %s (%s, %d)\n",
           atq->nome, atq->cor, atq->tropas,
           def->nome, def->cor, def->tropas);
    printf("Dado atacante: %d | Dado defensor: %d\n", dadoA, dadoD);

    if (dadoA >= dadoD) { // empate favorece atacante
        def->tropas -= 1;
        printf("Atacante venceu: defensor perde 1 tropa (agora %d).\n", def->tropas);
        if (def->tropas <= 0) { // conquista
            strncpy(def->cor, atq->cor, sizeof(def->cor)-1);
            def->cor[sizeof(def->cor)-1] = '\0';
            def->tropas = 1;
            if (atq->tropas > 1) atq->tropas -= 1;
            printf("Territorio %s conquistado! Agora pertence a %s.\n", def->nome, def->cor);
        }
    } else { // defensor vence
        if (atq->tropas > 0) atq->tropas -= 1;
        printf("Atacante perdeu e ficou com %d tropas.\n", atq->tropas);
    }
}

int main(void) {
    srand((unsigned int)time(NULL)); // inicializa aleatoriedade

    int n;
    printf("Quantos territorios deseja criar? ");
    if (scanf("%d", &n) != 1 || n <= 0) return 1;
    getchar(); // consome '\n'

// Alocação dinâmica do vetor de territórios
    Territorio *mapa = calloc((size_t)n, sizeof(Territorio));
    if (!mapa) return 1;

    char buffer[128];
// Cadastro de territórios
    for (int i = 0; i < n; ++i) {
        printf("\nTerritorio #%d nome: ", i+1);
        fgets(buffer, sizeof(buffer), stdin); limpa_newline(buffer);
        strncpy(mapa[i].nome, buffer, sizeof(mapa[i].nome)-1);
        mapa[i].nome[sizeof(mapa[i].nome)-1] = '\0';

        printf("Cor do exercito: ");
        fgets(buffer, sizeof(buffer), stdin); limpa_newline(buffer);
        strncpy(mapa[i].cor, buffer, sizeof(mapa[i].cor)-1);
        mapa[i].cor[sizeof(mapa[i].cor)-1] = '\0';

        while (1) {
            printf("Tropas: ");
            fgets(buffer, sizeof(buffer), stdin);
            if (sscanf(buffer, "%d", &mapa[i].tropas) == 1 && mapa[i].tropas >= 0) break;
            printf("Valor invalido.\n");
        }
    }

    char resp = 's';
// Loop interativo de ataques
    while (resp == 's' || resp == 'S') {
        exibirMapa(mapa, n);

        int ia, id;
        printf("\nIndice do atacante (1..%d): ", n);
        if (scanf("%d", &ia) != 1) break;
        printf("Indice do defensor (1..%d): ", n);
        if (scanf("%d", &id) != 1) break;
        getchar(); // consome '\n'

        if (ia < 1 || ia > n || id < 1 || id > n || ia == id) {
            printf("Indices invalidos.\n"); continue;
        }

        Territorio *atq = &mapa[ia-1];
        Territorio *def = &mapa[id-1];

        if (nomesIguaisIgnoreCase(atq->cor, def->cor)) {
            printf("Nao pode atacar territorio da mesma cor.\n"); continue;
        }
        if (atq->tropas < 2) {
            printf("Atacante precisa ter >= 2 tropas.\n"); continue;
        }

        atacar(atq, def);

        printf("\nContinuar atacando? (s/n): ");
        scanf(" %c", &resp);
        getchar();
    }

    free(mapa); // libera memória
    return 0;
}