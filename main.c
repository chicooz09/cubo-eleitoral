/* main.c - menu principal */
#include <stdio.h>
#include "eleicao.h"

int main(void)
{
    Eleicao e;
    char linha[TAM_LINHA];
    int op;

    inicializarEleicao(&e);
    for (;;) {
        exibirMenu();
        if (!lerLinha(linha)) { puts("\nEntrada encerrada. Saindo..."); return 0; }
        if (!lerInt(linha, &op)) op = -1;
        switch (op) {
        case 1: cadastrar(&e, 1); break;
        case 2: cadastrar(&e, 0); break;
        case 3: listar(&e, 1); break;
        case 4: listar(&e, 0); break;
        case 5: registrarVotos(&e); break;
        case 6: consultarVotosZona(&e); break;
        case 7: resultadoPorEstado(&e); break;
        case 8: mostrarResultadoGeral(&e); break;
        case 9: mostrarProgresso(&e); break;
        case 0: puts("Encerrando o programa..."); return 0;
        default: puts("Erro: opcao invalida!");
        }
    }
}
