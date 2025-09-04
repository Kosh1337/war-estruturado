# 🎲 WAR Estruturado – Projeto em C

Implementação em C de três versões evolutivas do jogo WAR, seguindo os níveis **Novato**, **Aventureiro** e **Mestre**, além de uma versão unificada que contém todas as fases em um único arquivo.

## 🚀 Pré-requisitos

- Ter um compilador C (GCC) instalado.
- No Windows: instale **MSYS2** ou use o **WSL**.
- No Linux/macOS: o `gcc` já vem ou pode ser instalado pelo gerenciador de pacotes.

## 🛠️ Como compilar e rodar

### Compilar arquivos separados por nível
```bash
gcc -std=c99 -Wall -Wextra -O2 level1-novato.c -o novato
gcc -std=c99 -Wall -Wextra -O2 level2-aventureiro.c -o aventureiro
gcc -std=c99 -Wall -Wextra -O2 level3-mestre.c -o mestre

# EXECUTAR

# Linux/macOS
./novato
./aventureiro
./mestre

# Windows (MSYS2 ou CMD)
.\novato.exe
.\aventureiro.exe
.\mestre.exe


# Compilar a versão unificada
gcc -std=c99 -Wall -Wextra -O2 war-estruturado.c -o war

# Executar:
# Linux/macOS
./war

# Windows
.\war.exe

🎯 Níveis do projeto

🟢 Nível Novato

Usa struct e vetor estático de 5 elementos.
Permite cadastrar territórios (nome, cor, tropas).
Exibe o estado atual do mapa.

Entrada: dados de cada território
Saída: tabela organizada com os territórios

🔵 Nível Aventureiro

Usa alocação dinâmica com calloc.
Adiciona função atacar() com números aleatórios (rand()).
Laço interativo para ataques sucessivos.
Empate favorece o atacante.

Entrada: número de territórios, depois índices do atacante/defensor
Saída: resultados de batalha e mapa atualizado

🟣 Nível Mestre

Código totalmente modularizado em funções.

Implementa missões aleatórias:

"Destruir o exército Verde"
"Conquistar 3 territórios"

Menu interativo:

Atacar
Verificar Missão
Sair

Entrada: escolha no menu e índices dos territórios
Saída: mapa atualizado, resultados de batalhas e status das missões

🟣 Versão completa: war-estruturado.c

O arquivo war-estruturado.c contém todas as fases (Novato, Aventureiro e Mestre) integradas em um único código.
Pode ser compilado da mesma forma:

gcc -std=c99 -Wall -Wextra -O2 war-estruturado.c -o war

Executar:

./war        # Linux/macOS
.\war.exe    # Windows

🗂️ Estrutura do projeto
/level1-novato.c
/level2-aventureiro.c
/level3-mestre.c
/war-estruturado.c
.gitignore
README.md

Observações:

No .gitignore estão configurados para ignorar executáveis (*.exe) e arquivos temporários do VSCode, mantendo apenas o código-fonte.
Para compilar e rodar, basta usar MSYS2, WSL, ou qualquer terminal que tenha GCC configurado.
Confirme que os arquivos .c estão na pasta do projeto antes de compilar:
ls
# Deve mostrar algo como:
# level1-novato.c  level2-aventureiro.c  level3-mestre.c  war-estruturado.c  README.md  .gitignore