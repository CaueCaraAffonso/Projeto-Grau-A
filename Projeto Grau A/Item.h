#pragma once
#include <string>

class Item {
private:
    std::string nome;
    std::string tipo; // 'c'=comum, 'r'=armadura, 'w'=arma
    bool usavelCombate;
    int bonusFA;
    int bonusDano;

public:
    Item(const std::string& n, const std::string& t, bool combate, int fa, int dano);
    Item();

    // Getters
    std::string getNome() const { return nome; }
    std::string getTipo() const { return tipo; }
    bool getUsavelCombate() const { return usavelCombate; }
    int getBonusFA() const { return bonusFA; }
    int getBonusDano() const { return bonusDano; }

    bool operator==(const Item& other) const {
        return nome == other.nome && tipo == other.tipo;
    }
};