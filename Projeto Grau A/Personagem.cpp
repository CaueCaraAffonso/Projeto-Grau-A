#include "Personagem.h"
#include <iostream>
#include <cstdlib>
#include <algorithm>

Personagem::Personagem() : nome(""), habilidade(0), energia(0), energiaMaxima(0),
sorte(0), tesouro(0) {
}


void Personagem::distribuirPontos(int hab, int ener, int sort) {
    habilidade = std::max(6, std::min(12, hab));
    energia = std::max(12, std::min(24, ener));
    energiaMaxima = energia;
    sorte = std::max(6, std::min(12, sort));
}

bool Personagem::testarSorte() {
    int rolagem = rand() % 6 + 1 + rand() % 6 + 1; // 2d6
    return rolagem <= sorte;
}

void Personagem::usarSorte() {
    if (sorte > 0) {
        sorte--;
    }
}

void Personagem::adicionarItem(const Item& item) {
    inventario.push_back(item);
}

void Personagem::removerItem(const std::string& nomeItem) {
    inventario.erase(
        std::remove_if(inventario.begin(), inventario.end(),
            [&](const Item& item) { return item.getNome() == nomeItem; }),
        inventario.end()
    );
}

void Personagem::equiparItem(const Item& item) {
    // Remove item do mesmo tipo se existir
    equipamentos.erase(
        std::remove_if(equipamentos.begin(), equipamentos.end(),
            [&](const Item& eq) { return eq.getTipo() == item.getTipo(); }),
        equipamentos.end()
    );
    equipamentos.push_back(item);
}

void Personagem::usarProvisao() {
    if (estaVivo()) {
        curar(4);
    }
}

void Personagem::curar(int quantidade) {
    energia = std::min(energiaMaxima, energia + quantidade);
}

void Personagem::receberDano(int dano) {
    energia -= dano;
    if (energia < 0) energia = 0;
}

bool Personagem::estaVivo() const {
    return energia > 0;
}

int Personagem::calcularAtaque() const {
    int base = habilidade + (rand() % 10 + 1);

    // Aplica bônus de equipamentos
    for (const auto& item : equipamentos) {
        if (item.getTipo() == "w") { // Arma
            base += item.getBonusFA();
        }
    }

    return base;
}

int Personagem::getFlag(const std::string& flag) const {
    auto it = flags.find(flag);
    return it != flags.end() ? it->second : 0;
}