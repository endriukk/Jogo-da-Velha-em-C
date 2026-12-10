#include <stdio.h>   // printf, scanf e getchar (entrada e saida de dados)
#include <stdlib.h>  // exit (encerrar o programa)

/*
   VARIAVEIS PRINCIPAIS
   tabuleiro -> matriz 3x3 que guarda os números das posicoes, X ou O
   jogador   -> simbolo de quem esta jogando (X ou O)
   jogadas   -> quantidade de jogadas validas na partida
   fim       -> 0 enquanto a partida continua, 1 quando termina
   vitoriasX, vitoriasO, empates -> placar
*/

/* preenche o tabuleiro com os números de 1 a 9 */
void inicializarTabuleiro(char tabuleiro[3][3]) {
    int linha, coluna;
    char posicao = '1';

    for (linha = 0; linha < 3; linha++) {
        for (coluna = 0; coluna < 3; coluna++) {
            tabuleiro[linha][coluna] = posicao;
            posicao++; // passa para o proximo número
        }
    }
}

/* mostra o tabuleiro na tela */
void mostrarTabuleiro(char tabuleiro[3][3]) {
    int linha;

    printf("\n");
    for (linha = 0; linha < 3; linha++) {
        printf(" %c | %c | %c \n", tabuleiro[linha][0], tabuleiro[linha][1], tabuleiro[linha][2]);

        // separador apenas entre as linhas
        if (linha < 2) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

/* lê um número do teclado (retorna -1 se for invalido) */
int lerNumero(void) {
    int numero, caractere, sobra = 0;
    int lidos = scanf("%d", &numero);

    // encerra se a entrada for fechada
    if (lidos == EOF) {
        exit(0);
    }

    // limpa o resto da linha e verifica se foi digitado algo a mais
    while ((caractere = getchar()) != '\n' && caractere != EOF) {
        if (caractere != ' ' && caractere != '\t' && caractere != '\r') {
            sobra = 1;
        }
    }

    // letras ou textos sao invalidos
    if (lidos != 1 || sobra == 1) {
        return -1;
    }
    return numero;
}

/* pede uma jogada válida e atualiza o tabuleiro */
void fazerJogada(char tabuleiro[3][3], char jogador) {
    int posicao, linha, coluna;

    while (1) {
        printf("Jogador %c, escolha uma posicao (1 a 9): ", jogador);
        posicao = lerNumero();

        // posicao inexistente
        if (posicao < 1 || posicao > 9) {
            printf("Posicao invalida! Digite um numero de 1 a 9.\n");
            continue; // volta para o inicio do laço
        }

        // converte a posicao (1 a 9) em linha e coluna (0 a 2)
        linha = (posicao - 1) / 3;
        coluna = (posicao - 1) % 3;

        // posicao ocupada
        if (tabuleiro[linha][coluna] == 'X' || tabuleiro[linha][coluna] == 'O') {
            printf("Posicao ocupada! Escolha outra.\n");
            continue;
        }

        tabuleiro[linha][coluna] = jogador; // marca a jogada
        break;
    }
}

/* vê se o jogador venceu (1 = sim, 0 = nao) */
int verificarVitoria(char tabuleiro[3][3], char jogador) {
    int i;

    for (i = 0; i < 3; i++) {
        if (tabuleiro[i][0] == jogador && tabuleiro[i][1] == jogador && tabuleiro[i][2] == jogador) {
            return 1;
        }
        if (tabuleiro[0][i] == jogador && tabuleiro[1][i] == jogador && tabuleiro[2][i] == jogador) {
            return 1;
        }
    }

    if (tabuleiro[0][0] == jogador && tabuleiro[1][1] == jogador && tabuleiro[2][2] == jogador) {
        return 1;
    }

    if (tabuleiro[0][2] == jogador && tabuleiro[1][1] == jogador && tabuleiro[2][0] == jogador) {
        return 1;
    }

    return 0;
}

/* controla uma partida */
char jogarPartida(void) {
    char tabuleiro[3][3];
    char jogador = 'X';
    int jogadas = 0;
    int fim = 0;
    char resultado = 'E';

    inicializarTabuleiro(tabuleiro);

    while (fim == 0) {
        mostrarTabuleiro(tabuleiro);
        fazerJogada(tabuleiro, jogador);
        jogadas++;

        // a vitoria é testada antes do empate
        if (verificarVitoria(tabuleiro, jogador)) {
            mostrarTabuleiro(tabuleiro);
            printf("Jogador %c venceu!\n", jogador);
            resultado = jogador;
            fim = 1;
        } else if (jogadas == 9) {
            mostrarTabuleiro(tabuleiro);
            printf("Empate! O tabuleiro esta cheio.\n");
            fim = 1;
        } else if (jogador == 'X') {
            jogador = 'O';
        } else {
            jogador = 'X';
        }
    }

    return resultado;
}

/* programa principal */
int main(void) {
    int vitoriasX = 0, vitoriasO = 0, empates = 0;
    int opcao;
    char resultado;

    printf("===== JOGO DA VELHA =====\n");

    do {
        resultado = jogarPartida();

        // atualiza o placar
        if (resultado == 'X') {
            vitoriasX++;
        } else if (resultado == 'O') {
            vitoriasO++;
        } else {
            empates++;
        }

        printf("\nPLACAR -> X: %d | O: %d | Empates: %d\n", vitoriasX, vitoriasO, empates);

        do {
            printf("Jogar novamente? (1 = sim, 0 = nao): ");
            opcao = lerNumero();
        } while (opcao != 0 && opcao != 1);

    } while (opcao == 1);

    printf("Obrigado por jogar!\n");
    return 0;
}