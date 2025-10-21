#include "Interface.h"
#include <iostream>
#include <limits>
#ifdef _WIN32
#include <windows.h>
#else
#include <stdlib.h>
#endif

// --------------------------------------------------
// Limpa a tela do console
// --------------------------------------------------
void Interface::limparTela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// --------------------------------------------------
// Pausa ate o usuario pressionar Enter
// --------------------------------------------------
void Interface::pausar() {
    std::cout << "\nPressione Enter para continuar...";
    std::cin.ignore(1024, '\n');
    std::cin.get();
}

// --------------------------------------------------
// Tela de abertura do jogo
// --------------------------------------------------
void Interface::mostrarTelaAbertura() {
    limparTela();
    std::cout << "=================================\n";
    std::cout << "    ASCENSAO DA CIGARRA\n";
    std::cout << "    Interactive eBook Game\n";
    std::cout << "=================================\n\n";

    std::cout << "1. Novo Jogo\n";
    std::cout << "2. Carregar Jogo\n";
    std::cout << "3. Creditos\n";
    std::cout << "4. Sair\n\n";
}

// --------------------------------------------------
// Mostra o inventario do personagem
// --------------------------------------------------
void Interface::mostrarTelaInventario(Personagem& personagem) {
    limparTela();
    std::cout << "=== INVENTARIO DO PERSONAGEM ===\n\n";

    mostrarStatus(personagem);

    std::cout << "ITENS NO INVENTARIO:\n";
    auto inventario = personagem.getInventario();
    if (inventario.empty()) {
        std::cout << "  Vazio\n";
    }
    else {
        for (const auto& item : inventario) {
            std::cout << "  - " << item.getNome();
            if (item.getTipo() == "w") std::cout << " (Arma)";
            else if (item.getTipo() == "r") std::cout << " (Armadura)";
            else if (item.getTipo() == "c") std::cout << " (Item Comum)";

            if (item.getUsavelCombate()) {
                std::cout << " [Usavel em combate]";
            }
            std::cout << "\n";
        }
    }

    std::cout << "\nITENS EQUIPADOS:\n";
    auto equipamentos = personagem.getEquipamentos();
    if (equipamentos.empty()) {
        std::cout << "  Nenhum item equipado\n";
    }
    else {
        for (const auto& item : equipamentos) {
            std::cout << "  - " << item.getNome();
            if (item.getTipo() == "w") std::cout << " (Arma)";
            else if (item.getTipo() == "r") std::cout << " (Armadura)";
            std::cout << "\n";
        }
    }

    pausar();
}

// --------------------------------------------------
// Mostra a tela de jogo com texto e opcoes
// --------------------------------------------------
void Interface::mostrarTelaJogo(const std::string& texto, const std::vector<std::pair<int, std::string>>& opcoes) {
    limparTela();
    std::cout << texto << "\n\n";

    for (size_t i = 0; i < opcoes.size(); i++) {
        std::cout << (i + 1) << ". " << opcoes[i].second << "\n";
    }
    std::cout << "\n";
}

// --------------------------------------------------
// Mostra a tela de combate
// --------------------------------------------------
void Interface::mostrarTelaCombate(const Personagem& personagem, const Monstro& monstro) {
    limparTela();
    std::cout << "=================================\n";
    std::cout << "           COMBATE\n";
    std::cout << "=================================\n\n";

    std::cout << "VOCE:\n";
    std::cout << "  Energia: " << personagem.getEnergia() << "/" << personagem.getEnergiaMaxima() << "\n";
    std::cout << "  Habilidade: " << personagem.getHabilidade() << "\n";
    std::cout << "  Sorte: " << personagem.getSorte() << "\n\n";

    std::cout << monstro.getNome() << ":\n";
    std::cout << "  Energia: " << monstro.getEnergia() << "\n";
    std::cout << "  Habilidade: " << monstro.getHabilidade() << "\n";
    std::cout << "  Sorte: " << monstro.getSorte() << "\n\n";

    std::cout << "---------------------------------\n\n";
}

// --------------------------------------------------
// Mostra os creditos
// --------------------------------------------------
void Interface::mostrarCreditos() {
    limparTela();
    std::cout << "=== CREDITOS ===\n\n";
    std::cout << "Desenvolvido por: Caue Affonso e Manuella Schmidt\n";
    std::cout << "Baseado no sistema Fighting Fantasy\n";
    std::cout << "Universidade do Vale do Rio dos Sinos\n\n";
    pausar();
}

// --------------------------------------------------
// Le uma entrada numerica do usuario
// --------------------------------------------------
int Interface::lerEntrada(int min, int max) {
    int escolha;
    while (true) {
        std::cout << "Escolha (" << min << "-" << max << "): ";
        std::cin >> escolha;

        if (std::cin.fail() || escolha < min || escolha > max) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            std::cout << "Opcao invalida! Tente novamente.\n";
        }
        else {
            std::cin.ignore(1024, '\n');
            return escolha;
        }
    }
}

// --------------------------------------------------
// Mostra o status do personagem
// --------------------------------------------------
void Interface::mostrarStatus(const Personagem& personagem) {
    std::cout << "\n=== STATUS ===\n";
    std::cout << "Habilidade: " << personagem.getHabilidade() << "\n";
    std::cout << "Energia: " << personagem.getEnergia() << "/" << personagem.getEnergiaMaxima() << "\n";
    std::cout << "Sorte: " << personagem.getSorte() << "\n";
    std::cout << "Tesouro: " << personagem.getTesouro() << " Geo\n\n";
}

// --------------------------------------------------
// Mostra o menu global
// --------------------------------------------------
int Interface::mostrarMenuGlobal() {
    std::cout << "\n---------------------------------\n";
    std::cout << "MENU GLOBAL:\n";
    std::cout << "1. Continuar jogo\n";
    std::cout << "2. Ver inventario\n";
    std::cout << "3. Salvar jogo\n";
    std::cout << "4. Sair do jogo\n";
    std::cout << "Escolha: ";

    return lerEntrada(1, 4);
}

// --------------------------------------------------
// Tela de criacao do personagem
// --------------------------------------------------
void Interface::mostrarTelaCriacaoPersonagem(Personagem& personagem) {
    limparTela();
    std::cout << "=== CRIACAO DO PERSONAGEM ===\n\n";

    std::cout << "Distribua 12 pontos extras entre os atributos:\n";
    std::cout << "Valores base: Habilidade(6), Energia(12), Sorte(6)\n";
    std::cout << "Limites: Habilidade(6-12), Energia(12-24), Sorte(6-12)\n\n";

    int hab, ener, sort;
    bool pontosValidos = false;

    do {
        std::cout << "Pontos em Habilidade (0-6 extras): ";
        std::cin >> hab;
        std::cout << "Pontos em Energia (0-12 extras): ";
        std::cin >> ener;
        std::cout << "Pontos em Sorte (0-6 extras): ";
        std::cin >> sort;

        // Verifica limites individuais
        bool limitesIndividuais = (hab >= 0 && hab <= 6) &&
            (ener >= 0 && ener <= 12) &&
            (sort >= 0 && sort <= 6);

        // Verifica soma total (exatamente 12 pontos extras)
        bool somaValida = (hab + ener + sort) == 12;

        if (!limitesIndividuais) {
            std::cout << "Erro: Pontos extras fora dos limites permitidos!\n";
            std::cout << "Habilidade: 0-6 pontos extras (max 12 total)\n";
            std::cout << "Energia: 0-12 pontos extras (max 24 total)\n";
            std::cout << "Sorte: 0-6 pontos extras (max 12 total)\n\n";
        }
        else if (!somaValida) {
            std::cout << "Erro: Voce deve distribuir exatamente 12 pontos! ";
            std::cout << "Total usado: " << (hab + ener + sort) << "/12\n\n";
        }
        else {
            pontosValidos = true;
        }

    } while (!pontosValidos);

    // Adiciona os pontos extras aos valores base
    int habilidadeFinal = 6 + hab;
    int energiaFinal = 12 + ener;
    int sorteFinal = 6 + sort;

    personagem.distribuirPontos(habilidadeFinal, energiaFinal, sorteFinal);

    std::cout << "\nPersonagem criado com sucesso!\n";
    std::cout << "Valores finais:\n";
    std::cout << "Habilidade: " << habilidadeFinal << " (6 + " << hab << ")\n";
    std::cout << "Energia: " << energiaFinal << " (12 + " << ener << ")\n";
    std::cout << "Sorte: " << sorteFinal << " (6 + " << sort << ")\n\n";
    mostrarStatus(personagem);
    pausar();
}