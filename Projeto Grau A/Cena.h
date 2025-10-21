#pragma once
#include <string>
#include <vector>
#include <utility>
#include "Monstro.h"
#include "Item.h"

class Cena {
private:
    int id;
    std::string texto;
    std::vector<std::pair<int, std::string>> opcoes;
    bool cenaMonstro;
    Monstro monstro;
    std::vector<Item> itens;
    bool testeSorte;
    int cenaSucessoSorte;
    int cenaFalhaSorte;
    std::string flag;
    int valorFlag;

public:
    Cena(int idCena, const std::string& txt);
    Cena();

    void adicionarOpcao(int proxCena, const std::string& descricao);
    void setMonstro(const Monstro& m);
    void adicionarItem(const Item& item);
    void setTesteSorte(int sucesso, int falha);
    void setFlag(const std::string& f, int valor);

    // Getters
    int getId() const { return id; }
    std::string getTexto() const { return texto; }
    std::vector<std::pair<int, std::string>> getOpcoes() const { return opcoes; }
    bool isCenaMonstro() const { return cenaMonstro; }
    Monstro getMonstro() const { return monstro; }
    std::vector<Item> getItens() const { return itens; }
    bool hasTesteSorte() const { return testeSorte; }
    int getCenaSucessoSorte() const { return cenaSucessoSorte; }
    int getCenaFalhaSorte() const { return cenaFalhaSorte; }
    std::string getFlag() const { return flag; }
    int getValorFlag() const { return valorFlag; }
};