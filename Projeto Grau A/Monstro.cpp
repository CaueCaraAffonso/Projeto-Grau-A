#include "Monstro.h"
#include <cstdlib>
#include <algorithm>

Monstro::Monstro(const std::string& n, int hab, int ener, int sort, int tes, int prov,
                 const Item& it, int cenaV, int cenaD)
    : nome(n),
      habilidade(hab),
      energia(ener),
      sorte(sort),
      tesouro(tes),
      provisoes(prov),
      item(it),
      temItem(true),
      cenaVitoria(cenaV),
      cenaDerrota(cenaD)
{
}

Monstro::Monstro(const std::string& n, int hab, int ener, int sort, int tes, int prov,
                 int cenaV, int cenaD)
    : nome(n),
      habilidade(hab),
      energia(ener),
      sorte(sort),
      tesouro(tes),
      provisoes(prov),
      temItem(false),
      cenaVitoria(cenaV),
      cenaDerrota(cenaD)
{   
}

Monstro::Monstro()
    : nome(""),
      habilidade(0),
      energia(0),
      sorte(0),
      tesouro(0),
      provisoes(0),
      item(),
      temItem(false),
      cenaVitoria(0),
      cenaDerrota(0)
{
}

void Monstro::receberDano(int dano) {
    energia = std::max(0, energia - dano);
}

bool Monstro::estaDerrotado() const {
    return energia <= 0;
}

int Monstro::calcularAtaque() const {
    int dado = rand() % 10 + 1; // 1-10
    return habilidade + dado;
}