#pragma once
#include <string>
#include <vector>
#include <map>
#include "Item.h"

class Personagem {
private:
    std::string nome;
    int habilidade;
    int energia;
    int energiaMaxima;
    int sorte;
    int tesouro;
    std::vector<Item> inventario;
    std::vector<Item> equipamentos;
    std::map<std::string, int> flags;

public:
    Personagem();
    void distribuirPontos(int hab, int ener, int sort);
    bool testarSorte();
    void usarSorte();
    void adicionarItem(const Item& item);
    void removerItem(const std::string& nomeItem);
    void equiparItem(const Item& item);
    void usarProvisao();
    void curar(int quantidade);
    void receberDano(int dano);
    bool estaVivo() const;
    int calcularAtaque() const;

    // Getters
    std::string getNome() const { return nome; }
    int getHabilidade() const { return habilidade; }
    int getEnergia() const { return energia; }
    int getEnergiaMaxima() const { return energiaMaxima; }
    int getSorte() const { return sorte; }
    int getTesouro() const { return tesouro; }
    std::vector<Item> getInventario() const { return inventario; }
    std::vector<Item> getEquipamentos() const { return equipamentos; }

    // Setters
    void setNome(const std::string& n) { nome = n; }
    void setTesouro(int t) { tesouro = t; }
    void setFlag(const std::string& flag, int valor) { flags[flag] = valor; }
    int getFlag(const std::string& flag) const;
};