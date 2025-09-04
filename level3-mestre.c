#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Estrutura do território */
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

/* Estrutura do jogador, incluindo missão */
typedef struct {
    char cor[10]; // cor do exército do jogador
    char *missao; // missão atribuída dinamicamente
} Jogador;

/* Remove '\n' do final da string */
void limpa_newline(char *s) {
    size_t l = strlen(s);
    if (l && s[l-1] == '\n') s[l-1] = '\0';
}

/* Exibe o mapa */
void exibirMapa(const Territorio *mapa, int n) {
    printf("\nIdx | Nome                          | Cor       | Tropas\n");
    printf("----+-------------------------------+-----------+--------\n");
    for (int i = 0; i < n; ++i)
        printf("%3d | %-29s | %-9s | %6d\n", i+1, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
}

/* Função de ataque entre territórios */
void atacar(Territorio *atq, Territorio *def) {
    int dadoA = (rand() % 6) + 1;
    int dadoD = (rand() % 6) + 1;
    printf("\nAtaque: %s (%s, %d) -> %s (%s, %d)\n",
           atq->nome, atq->cor, atq->tropas,
           def->nome, def->cor, def->tropas);
    printf("Dado atacante: %d | Dado defensor: %d\n", dadoA, dadoD);

    if (dadoA >= dadoD) { // empate favorece atacante
        def->tropas -= 1;
        printf("Atacante venceu! Defensor perde 1 tropa (%d).\n", def->tropas);
        if (def->tropas <= 0) {
            strncpy(def->cor, atq->cor, sizeof(def->cor)-1);
            def->cor[sizeof(def->cor)-1] = '\0';
            def->tropas = 1;
            if (atq->tropas > 1) atq->tropas -= 1;
            printf("Territorio conquistado por %s!\n", def->cor);
        }
    } else {
        if (atq->tropas > 0) atq->tropas -= 1;
        printf("Defensor resistiu, atacante perdeu 1 tropa (%d).\n", atq->tropas);
    }
}

/* Atribui missão aleatória ao jogador */
void atribuirMissao(char **destino, const char *missoes[], int total) {
    int idx = rand() % total;
    *destino = malloc(strlen(missoes[idx]) + 1);
    strcpy(*destino, missoes[idx]);
}

/* Verifica se missão foi cumprida */
int verificarMissao(const char *missao, const Jogador *j, const Territorio *mapa, int n) {
    if (strcmp(missao, "Conquistar 3 territorios") == 0) {
        int count = 0;
        for (int i = 0; i < n; i++) {
            if (strcmp(mapa[i].cor, j->cor) == 0) count++;
        }
        return count >= 3;
    }
    if (strcmp(missao, "Destruir o exército Verde") == 0) {
        for (int i = 0; i < n; i++) {
            if (strcmp(mapa[i].cor, "Verde") == 0) return 0;
        }
        return 1;
    }
    return 0;
}

int main(void) {
    srand((unsigned)time(NULL));

    int n;
    printf("Quantos territorios (ex.: 5): ");
    if (scanf("%d", &n) != 1 || n <= 0) return 1;
    getchar();

    // Alocação dinâmica de territórios
    Territorio *mapa = calloc((size_t)n, sizeof(Territorio));
    if (!mapa) return 1;

    char buffer[128];
    // Cadastro dos territórios
    for (int i = 0; i < n; i++) {
        printf("\nNome do territorio #%d: ", i+1);
        fgets(buffer, sizeof(buffer), stdin); limpa_newline(buffer);
        strncpy(mapa[i].nome, buffer, sizeof(mapa[i].nome)-1);
        mapa[i].nome[sizeof(mapa[i].nome)-1] = '\0';

        printf("Cor do exercito: ");
        fgets(buffer, sizeof(buffer), stdin); limpa_newline(buffer);
        strncpy(mapa[i].cor, buffer, sizeof(mapa[i].cor)-1);
        mapa[i].cor[sizeof(mapa[i].cor)-1] = '\0';

        printf("Tropas: ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%d", &mapa[i].tropas);
    }

    Jogador jog[2];
    // Cadastro dos jogadores
    for (int i = 0; i < 2; i++) {
        printf("\nCor do Jogador %d: ", i+1);
        fgets(buffer, sizeof(buffer), stdin); limpa_newline(buffer);
        strncpy(jog[i].cor, buffer, sizeof(jog[i].cor)-1);
        jog[i].cor[sizeof(jog[i].cor)-1] = '\0';
        jog[i].missao = NULL;
    }

    const char *missoes[] = {
        "Destruir o exército Verde",
        "Conquistar 3 territorios"
    };
    int totalMissoes = sizeof(missoes) / sizeof(missoes[0]);

    // Atribuição de missões
    for (int i = 0; i < 2; i++) atribuirMissao(&jog[i].missao, missoes, totalMissoes);

    int op;
    // Menu interativo
    do {
        printf("\n=== MENU ===\n1 - Atacar\n2 - Verificar Missao\n0 - Sair\nEscolha: ");
        if (scanf("%d", &op) != 1) break;
        getchar();

        if (op == 1) {
            exibirMapa(mapa, n);
            int ia, id;
            printf("Indice atacante: "); scanf("%d", &ia);
            printf("Indice defensor: "); scanf("%d", &id);
            getchar();
            if (ia>=1 && ia<=n && id>=1 && id<=n && ia!=id) {
                atacar(&mapa[ia-1], &mapa[id-1]);
            }
        } else if (op == 2) {
            for (int i = 0; i < 2; i++) {
                int ok = verificarMissao(jog[i].missao, &jog[i], mapa, n);
                printf("Jogador %d (%s) - Missao: %s => %s\n",
                       i+1, jog[i].cor, jog[i].missao,
                       ok ? "CUMPRIDA" : "NAO CUMPRIDA");
            }
        }
    } while (op != 0);

    // Libera memória das missões e do mapa
    for (int i = 0; i < 2; i++) free(jog[i].missao);
    free(mapa);

    return 0;
}