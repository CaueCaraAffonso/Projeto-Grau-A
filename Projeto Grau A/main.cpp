#include "JogoManager.h"
#include "Interface.h"
#include <iostream>

int main() {
    JogoManager jogo;
    int opcao;


    do {
        Interface::mostrarTelaAbertura();
        opcao = Interface::lerEntrada(1, 4);

        switch (opcao) {
        case 1:
            jogo.novoJogo();
            break;
        case 2:
            jogo.carregarJogo();
            break;
        case 3:
            Interface::mostrarCreditos();
            break;
        case 4:
            std::cout << "Saindo do jogo...\n";
            break;
        }
    } while (opcao != 4);

    return 0;
}