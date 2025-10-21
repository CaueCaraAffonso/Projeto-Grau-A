#pragma once
#include <string>
#include "Item.h"

class Monstro {
private:
    std::string nome;
    int habilidade;
    int energia;
    int sorte;
    int tesouro;
    int provisoes;
    Item item;
    bool temItem;
    int cenaVitoria;
    int cenaDerrota;

public:
    Monstro(const std::string& n, int hab, int ener, int sort, int tes, int prov, const Item& it, int cenaV, int cenaD);
    Monstro(const std::string& n, int hab, int ener, int sort, int tes, int prov, int cenaV, int cenaD);
    Monstro();

    // Getters
    std::string getNome() const { return nome; }
    int getHabilidade() const { return habilidade; }
    int getEnergia() const { return energia; }
    int getSorte() const { return sorte; }
    int getTesouro() const { return tesouro; }
    int getProvisoes() const { return provisoes; }
    Item getItem() const { return item; }
    bool getTemItem() const { return temItem; }
    int getCenaVitoria() const { return cenaVitoria; }
    int getCenaDerrota() const { return cenaDerrota; }

    void receberDano(int dano);
    bool estaDerrotado() const;
    int calcularAtaque() const;
};