#include <stdio.h>
#include <string.h>

/*
 * Estrutura Territorio:
 * Armazena informações de cada território:
 * - Nome: nome do território (máx. 29 caracteres + '\0').
 * - Cor: cor do exército dominante (máx. 9 caracteres + '\0').
 * - Tropas: quantidade de tropas no território
 */
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

/*
 * Função limpa_newline:
 * Remove o '\n' do final de uma string, caso exista
 * Usada para limpar o buffer do fgets
 */
void limpa_newline(char *s) {
    size_t l = strlen(s);
    if (l && s[l-1] == '\n') s[l-1] = '\0';
}

int main(void) {
    Territorio mapa[5];   //Vetor estático com 5 territórios
    char buffer[128];     //Buffer temporário para entrada de strings

    printf("=== WAR Estruturado - Nivel Novato ===\n\n");

// Loop para cadastrar os 5 territórios
    for (int i = 0; i < 5; ++i) {
        printf("Cadastro do territorio #%d\n", i+1);

// Entrada do nome
        printf("Nome: ");
        fgets(buffer, sizeof(buffer), stdin);
        limpa_newline(buffer);
        strncpy(mapa[i].nome, buffer, sizeof(mapa[i].nome)-1);
        mapa[i].nome[sizeof(mapa[i].nome)-1] = '\0'; // Garante terminação

// Entrada da cor do exército
        printf("Cor do exercito: ");
        fgets(buffer, sizeof(buffer), stdin);
        limpa_newline(buffer);
        strncpy(mapa[i].cor, buffer, sizeof(mapa[i].cor)-1);
        mapa[i].cor[sizeof(mapa[i].cor)-1] = '\0';

// Entrada do número de tropas
        while (1) {
            printf("Tropas (>=0): ");
            fgets(buffer, sizeof(buffer), stdin);
            if (sscanf(buffer, "%d", &mapa[i].tropas) == 1 && mapa[i].tropas >= 0) break;
            printf("Valor invalido. Tente novamente.\n");
        }
        printf("\n");
    }

// Exibição organizada do mapa
    printf("Idx | Nome                          | Cor       | Tropas\n");
    printf("----+-------------------------------+-----------+--------\n");
    for (int i = 0; i < 5; ++i) {
        printf("%3d | %-29s | %-9s | %6d\n", i+1, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }

    return 0;
}