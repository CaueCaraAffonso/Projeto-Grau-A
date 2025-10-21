#include "Cena.h"

Cena::Cena(int idCena, const std::string& txt)
    : id(idCena), texto(txt), cenaMonstro(false), testeSorte(false),
    cenaSucessoSorte(0), cenaFalhaSorte(0), valorFlag(0) {  
}

Cena::Cena() : id(0), texto(""), cenaMonstro(false), testeSorte(false),
cenaSucessoSorte(0), cenaFalhaSorte(0), valorFlag(0) {
}

void Cena::adicionarOpcao(int proxCena, const std::string& descricao) {
    opcoes.push_back(std::make_pair(proxCena, descricao));
}

void Cena::setMonstro(const Monstro& m) {
    monstro = m;
    cenaMonstro = true;
}

void Cena::adicionarItem(const Item& item) {
    itens.push_back(item);
}

void Cena::setTesteSorte(int sucesso, int falha) {
    testeSorte = true;
    cenaSucessoSorte = sucesso;
    cenaFalhaSorte = falha;
}

void Cena::setFlag(const std::string& f, int valor) {
    flag = f;
    valorFlag = valor;
}