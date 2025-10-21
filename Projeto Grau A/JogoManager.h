#pragma once
#include <string>
#include <map>
#include <vector>
#include "Personagem.h"
#include "Cena.h"

class JogoManager {
private:
    Personagem personagem;
    std::map<int, Cena> cenas;
    int cenaAtual;
    std::vector<int> cenasVisitadas;
    bool jogoSalvo;
    std::string arquivoSave;

    void carregarCenas();
    Cena parseCenaMonstro(int id, std::ifstream& arquivo, const std::string& primeiraLinha);
    Cena parseCenaNormal(int id, std::ifstream& arquivo);

public:
    JogoManager();

    void novoJogo();
    void carregarJogo();
    void salvarJogo();
    void executarCena(int numeroCena);
    void combate(Monstro& monstro);
    void processarTesteSorte(int cenaSucesso, int cenaFalha);

    Personagem& getPersonagem() { return personagem; }
    int getCenaAtual() const { return cenaAtual; }
};