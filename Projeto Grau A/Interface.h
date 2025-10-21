#pragma once
#include <string>
#include "Personagem.h"
#include "Monstro.h"

class Interface {
public:
    static void mostrarTelaAbertura();
    static void mostrarTelaInventario(Personagem& personagem);
    static void mostrarTelaJogo(const std::string& texto, const std::vector<std::pair<int, std::string>>& opcoes);
    static void mostrarTelaCombate(const Personagem& personagem, const Monstro& monstro);
    static void mostrarCreditos();
    static int lerEntrada(int min, int max);
    static void limparTela();
    static void pausar();
    static void mostrarStatus(const Personagem& personagem);
    static int mostrarMenuGlobal();
    static void mostrarTelaCriacaoPersonagem(Personagem& personagem);

};  