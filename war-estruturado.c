// ==============================
// LEVEL 1 - NOVATO
// ==============================

#include <stdio.h>
#include <string.h>

// Struct que representa um território
typedef struct {
    char nome[30];  // Nome do território
    char cor[10];   // Cor do exército dominante
    int tropas;     // Número de tropas
} Territorio;

// Função para remover '\n' do final da string lida por fgets
void limpa_newline(char *s) {
    size_t l = strlen(s);
    if (l && s[l-1] == '\n') s[l-1] = '\0';
}

int main(void) {
    Territorio mapa[5];  // Vetor estático com 5 territórios
    char buffer[128];    // Buffer temporário para entrada de strings

    printf("=== WAR Estruturado - Nivel Novato ===\n\n");

    // Cadastro dos 5 territórios
    for (int i = 0; i < 5; ++i) {
        printf("Cadastro do territorio #%d\n", i+1);

        printf("Nome: ");
        fgets(buffer, sizeof(buffer), stdin);
        limpa_newline(buffer);
        strncpy(mapa[i].nome, buffer, sizeof(mapa[i].nome)-1);

        printf("Cor do exercito: ");
        fgets(buffer, sizeof(buffer), stdin);
        limpa_newline(buffer);
        strncpy(mapa[i].cor, buffer, sizeof(mapa[i].cor)-1);

        while (1) {
            printf("Tropas (>=0): ");
            fgets(buffer, sizeof(buffer), stdin);
            if (sscanf(buffer, "%d", &mapa[i].tropas) == 1 && mapa[i].tropas >= 0) break;
            printf("Valor invalido. Tente novamente.\n");
        }
        printf("\n");
    }

    // Exibição do mapa
    printf("Idx | Nome                          | Cor       | Tropas\n");
    printf("----+-------------------------------+-----------+--------\n");
    for (int i = 0; i < 5; ++i) {
        printf("%3d | %-29s | %-9s | %6d\n", i+1, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }

    return 0;
}

// ==============================
// LEVEL 2 - AVENTUREIRO
// ==============================

#include <stdlib.h>
#include <time.h>

// Mesma struct Territorio do nível Novato
// typedef struct {
//     char nome[30];
//     char cor[10];
//     int tropas;
// } Territorio;

// Função para remover '\n' de strings
// void limpa_newline(char *s);

// Exibe o mapa completo
void exibirMapa(const Territorio *mapa, int n) {
    printf("\nIdx | Nome                          | Cor       | Tropas\n");
    printf("----+-------------------------------+-----------+--------\n");
    for (int i = 0; i < n; ++i)
        printf("%3d | %-29s | %-9s | %6d\n", i+1, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
}

// Compara duas strings ignorando maiúsculas/minúsculas
int nomesIguaisIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        char ca = (*a >= 'A' && *a <= 'Z') ? *a + 32 : *a;
        char cb = (*b >= 'A' && *b <= 'Z') ? *b + 32 : *b;
        if (ca != cb) return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

// Função de ataque entre territórios
void atacar(Territorio *atq, Territorio *def) {
    int dadoA = (rand() % 6) + 1;
    int dadoD = (rand() % 6) + 1;
    printf("\nAtaque: %s (%s, %d) -> %s (%s, %d)\n",
           atq->nome, atq->cor, atq->tropas,
           def->nome, def->cor, def->tropas);
    printf("Dado atacante: %d | Dado defensor: %d\n", dadoA, dadoD);

    if (dadoA >= dadoD) { // empate favorece atacante
        def->tropas -= 1;
        printf("Atacante venceu: defensor perde 1 tropa (agora %d).\n", def->tropas);
        if (def->tropas <= 0) {  // conquista do território
            strncpy(def->cor, atq->cor, sizeof(def->cor)-1);
            def->cor[sizeof(def->cor)-1] = '\0';
            def->tropas = 1;
            if (atq->tropas > 1) atq->tropas -= 1;
            printf("Territorio %s conquistado! Agora pertence a %s.\n", def->nome, def->cor);
        }
    } else {
        if (atq->tropas > 0) atq->tropas -= 1;
        printf("Atacante perdeu e ficou com %d tropas.\n", atq->tropas);
    }
}

int main(void) {
    srand((unsigned int)time(NULL)); // inicializa aleatoriedade

    int n;
    printf("Quantos territorios deseja criar? ");
    if (scanf("%d", &n) != 1 || n <= 0) return 1;
    getchar(); // limpa '\n' do buffer

    Territorio *mapa = calloc((size_t)n, sizeof(Territorio)); // alocação dinâmica
    if (!mapa) return 1;

    char buffer[128];
    for (int i = 0; i < n; ++i) {
        printf("\nTerritorio #%d nome: ", i+1);
        fgets(buffer, sizeof(buffer), stdin); limpa_newline(buffer);
        strncpy(mapa[i].nome, buffer, sizeof(mapa[i].nome)-1);

        printf("Cor do exercito: ");
        fgets(buffer, sizeof(buffer), stdin); limpa_newline(buffer);
        strncpy(mapa[i].cor, buffer, sizeof(mapa[i].cor)-1);

        while (1) {
            printf("Tropas: ");
            fgets(buffer, sizeof(buffer), stdin);
            if (sscanf(buffer, "%d", &mapa[i].tropas) == 1 && mapa[i].tropas >= 0) break;
            printf("Valor invalido.\n");
        }
    }

    char resp = 's';
    while (resp == 's' || resp == 'S') {
        exibirMapa(mapa, n);
        int ia, id;
        printf("\nIndice do atacante (1..%d): ", n);
        if (scanf("%d", &ia) != 1) break;
        printf("Indice do defensor (1..%d): ", n);
        if (scanf("%d", &id) != 1) break;
        getchar();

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

// ==============================
// LEVEL 3 - MESTRE
// ==============================

// Struct do território
// typedef struct {
//     char nome[30];
//     char cor[10];
//     int tropas;
// } Territorio;

// Struct do jogador, que armazena cor e missão
typedef struct {
    char cor[10];   // Cor do jogador
    char *missao;   // Ponteiro para missão alocada dinamicamente
} Jogador;

// Função para remover '\n' do final da string
// void limpa_newline(char *s);

// Exibe mapa atualizado
// void exibirMapa(const Territorio *mapa, int n);

// Função de ataque
// void atacar(Territorio *atq, Territorio *def);

// Atribui missão aleatória ao jogador
void atribuirMissao(char **destino, const char *missoes[], int total) {
    int idx = rand() % total;
    *destino = malloc(strlen(missoes[idx]) + 1);
    strcpy(*destino, missoes[idx]);
}

// Verifica se o jogador cumpriu a missão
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

    Territorio *mapa = calloc((size_t)n, sizeof(Territorio));
    if (!mapa) return 1;

    char buffer[128];
    // Cadastro de territórios
    for (int i = 0; i < n; i++) {
        printf("\nNome do territorio #%d: ", i+1);
        fgets(buffer, sizeof(buffer), stdin); limpa_newline(buffer);
        strncpy(mapa[i].nome, buffer, sizeof(mapa[i].nome)-1);

        printf("Cor do exercito: ");
        fgets(buffer, sizeof(buffer), stdin); limpa_newline(buffer);
        strncpy(mapa[i].cor, buffer, sizeof(mapa[i].cor)-1);

        printf("Tropas: ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%d", &mapa[i].tropas);
    }

    Jogador jog[2];
    for (int i = 0; i < 2; i++) {
        printf("\nCor do Jogador %d: ", i+1);
        fgets(buffer, sizeof(buffer), stdin); limpa_newline(buffer);
        strncpy(jog[i].cor, buffer, sizeof(jog[i].cor)-1);
        jog[i].missao = NULL;
    }

    const char *missoes[] = {
        "Destruir o exército Verde",
        "Conquistar 3 territorios"
    };
    int totalMissoes = sizeof(missoes) / sizeof(missoes[0]);

    // Atribuindo missão aleatória para cada jogador
    for (int i = 0; i < 2; i++) atribuirMissao(&jog[i].missao, missoes, totalMissoes);

    int op;
    do {
        printf("\n=== MENU ===\n1 - Atacar\n2 - Verificar Missao\n0 - Sair\nEscolha: ");
        if (scanf("%d", &op) != 1) break;
        getchar();

        if (op == 1) {  // Atacar
            exibirMapa(mapa, n);
            int ia, id;
            printf("Indice atacante: "); scanf("%d", &ia);
            printf("Indice defensor: "); scanf("%d", &id);
            getchar();
            if (ia>=1 && ia<=n && id>=1 && id<=n && ia!=id) {
                atacar(&mapa[ia-1], &mapa[id-1]);
            }
        } else if (op == 2) {  // Verificar missão
            for (int i = 0; i < 2; i++) {
                int ok = verificarMissao(jog[i].missao, &jog[i], mapa, n);
                printf("Jogador %d (%s) - Missao: %s => %s\n",
                       i+1, jog[i].cor, jog[i].missao,
                       ok ? "CUMPRIDA" : "NAO CUMPRIDA");
            }
        }
    } while (op != 0);

    // Libera memória
    for (int i = 0; i < 2; i++) free(jog[i].missao);
    free(mapa);
    return 0;
}