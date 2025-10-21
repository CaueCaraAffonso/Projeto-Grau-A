#include "JogoManager.h"
#include "Interface.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>
#include <ctime>

// --------------------------------------------------
// Construtor
// --------------------------------------------------
JogoManager::JogoManager() : cenaAtual(1), jogoSalvo(false) {
    srand(time(0));
    carregarCenas();
}

// --------------------------------------------------
// Carrega todas as cenas do jogo
// --------------------------------------------------
void JogoManager::carregarCenas() {
    for (int i = 1; i <= 1000; i++) {
        std::string filename = "cenas/" + std::to_string(i) + ".txt";
        std::ifstream arquivo(filename);

        if (!arquivo.is_open()) {
            continue;
        }

        std::string primeiraLinha;
        std::getline(arquivo, primeiraLinha);

        Cena cena;
        if (primeiraLinha == "m") {
            cena = parseCenaMonstro(i, arquivo, primeiraLinha);
        }
        else {
            arquivo.seekg(0);
            cena = parseCenaNormal(i, arquivo);
        }

        cenas[i] = cena;
        arquivo.close();
    }
}

// --------------------------------------------------
// Faz o parse de uma cena de monstro
// --------------------------------------------------
Cena JogoManager::parseCenaMonstro(int id, std::ifstream& arquivo, const std::string& primeiraLinha) {
    std::string linha;
    std::string texto;
    std::string nome;
    int habilidade = 0, energia = 0, sorte = 0, tesouro = 0, provisoes = 0;
    Item item("", "c", false, 0, 0);
    bool temItem = false;
    int cenaVitoria = 0, cenaDerrota = 0;

    // Le texto descritivo
    while (std::getline(arquivo, linha) && linha.substr(0, 2) != "N:") {
        if (!linha.empty()) {
            texto += linha + "\n";
        }
    }

    // Parse dos atributos do monstro
    while (std::getline(arquivo, linha)) {
        if (linha.substr(0, 2) == "N:") {
            nome = linha.substr(3);
        }
        else if (linha.substr(0, 2) == "H:") {
            habilidade = std::stoi(linha.substr(3));
        }
        else if (linha.substr(0, 2) == "E:") {
            energia = std::stoi(linha.substr(3));
        }
        else if (linha.substr(0, 2) == "S:") {
            sorte = std::stoi(linha.substr(3));
        }
        else if (linha.substr(0, 2) == "T:") {
            tesouro = std::stoi(linha.substr(3));
        }
        else if (linha.substr(0, 2) == "P:") {
            provisoes = std::stoi(linha.substr(3));
        }
        else if (linha.substr(0, 2) == "I:") {
            std::string itemStr = linha.substr(3);
            std::stringstream ss(itemStr);
            std::string token;
            std::vector<std::string> partes;

            while (std::getline(ss, token, ';')) {
                partes.push_back(token);
            }

            if (partes.size() == 5) {
                item = Item(partes[0], partes[1], partes[2] == "1",
                    std::stoi(partes[3]), std::stoi(partes[4]));
                temItem = true;
            }
        }
        else if (linha.find(';') != std::string::npos && linha.length() < 10) {
            size_t pos = linha.find(';');
            cenaVitoria = std::stoi(linha.substr(0, pos));
            cenaDerrota = std::stoi(linha.substr(pos + 1));
            break;
        }
    }

    Cena cena(id, texto);
    Monstro monstro = temItem ?
        Monstro(nome, habilidade, energia, sorte, tesouro, provisoes, item, cenaVitoria, cenaDerrota) :
        Monstro(nome, habilidade, energia, sorte, tesouro, provisoes, cenaVitoria, cenaDerrota);

    cena.setMonstro(monstro);
    return cena;
}

// --------------------------------------------------
// Faz o parse de uma cena normal
// --------------------------------------------------
Cena JogoManager::parseCenaNormal(int id, std::ifstream& arquivo) {
    std::string linha;
    std::string texto;
    std::vector<std::pair<int, std::string>> opcoes;
    std::vector<Item> itens;
    bool testeSorte = false;
    int sucessoSorte = 0, falhaSorte = 0;
    std::string flag;
    int valorFlag = 0;

    // Le todo o conteudo do arquivo
    while (std::getline(arquivo, linha)) {
        // Processa itens (I:)
        if (linha.substr(0, 2) == "I:") {
            std::string itemStr = linha.substr(3);
            std::stringstream ss(itemStr);
            std::string token;
            std::vector<std::string> partes;

            while (std::getline(ss, token, ';')) {
                partes.push_back(token);
            }

            if (partes.size() == 5) {
                Item item(partes[0], partes[1], partes[2] == "1",
                    std::stoi(partes[3]), std::stoi(partes[4]));
                itens.push_back(item);
            }
        }
        // Processa CHECK: SORTE
        else if (linha.substr(0, 12) == "CHECK: SORTE") {
            std::string sorteStr = linha.substr(12);
            if (!sorteStr.empty() && sorteStr[0] == ';') {
                sorteStr = sorteStr.substr(1);
            }

            std::stringstream ss(sorteStr);
            std::string token;
            std::vector<std::string> partes;

            while (std::getline(ss, token, ';')) {
                partes.push_back(token);
            }

            if (partes.size() == 2) {
                testeSorte = true;
                sucessoSorte = std::stoi(partes[0]);
                falhaSorte = std::stoi(partes[1]);
                std::cout << "DEBUG: Cena " << id << " - Teste de Sorte configurado: "
                    << sucessoSorte << " (sucesso), " << falhaSorte << " (falha)" << std::endl;
            }
        }
        // Processa flags
        else if (linha.substr(0, 5) == "FLAG:") {
            size_t pos = linha.find(' ', 6);
            if (pos != std::string::npos) {
                flag = linha.substr(6, pos - 6);
                valorFlag = std::stoi(linha.substr(pos + 1));
            }
        }
        // Processa tesouro (T:)
        else if (linha.substr(0, 2) == "T:") {
            // Tesouro - processado durante execucao
        }
        // Processa opcoes (#X: descricao)
        else if (linha[0] == '#' && isdigit(linha[1])) {
            size_t pos = linha.find(':');
            if (pos != std::string::npos) {
                int proxCena = std::stoi(linha.substr(1, pos - 1));
                std::string descricao = linha.substr(pos + 2);  
                opcoes.push_back(std::make_pair(proxCena, descricao));
            }
        }
        // Texto normal da cena
        else {
            if (!linha.empty()) {
                texto += linha + "\n";
            }
        }
    }

    Cena cena(id, texto);
    for (const auto& opcao : opcoes) {
        cena.adicionarOpcao(opcao.first, opcao.second);
    }
    for (const auto& item : itens) {
        cena.adicionarItem(item);
    }
    if (testeSorte) {
        cena.setTesteSorte(sucessoSorte, falhaSorte);
        std::cout << "DEBUG: Teste de sorte configurado na cena " << id << std::endl;
    }
    if (!flag.empty()) {
        cena.setFlag(flag, valorFlag);
    }

    return cena;
}

// --------------------------------------------------
// Inicia um novo jogo
// --------------------------------------------------
void JogoManager::novoJogo() {
    personagem = Personagem();
    cenaAtual = 1;
    cenasVisitadas.clear();

    Interface::mostrarTelaCriacaoPersonagem(personagem);
    executarCena(cenaAtual);
}

// --------------------------------------------------
// Executa uma cena
// --------------------------------------------------
void JogoManager::executarCena(int numeroCena) {
    std::cout << "DEBUG: Executando cena " << numeroCena << std::endl;

    if (cenas.find(numeroCena) == cenas.end()) {
        std::cout << "Cena " << numeroCena << " nao encontrada!\n";
        Interface::pausar();
        return;
    }

    cenaAtual = numeroCena;
    cenasVisitadas.push_back(numeroCena);

    Cena& cena = cenas[numeroCena];

    std::cout << "DEBUG: Cena " << numeroCena << " - isCenaMonstro: " << cena.isCenaMonstro() << std::endl;
    std::cout << "DEBUG: Cena " << numeroCena << " - hasTesteSorte: " << cena.hasTesteSorte() << std::endl;
    std::cout << "DEBUG: Cena " << numeroCena << " - Numero de opcoes: " << cena.getOpcoes().size() << std::endl;

    // Processa flags primeiro
    if (!cena.getFlag().empty()) {
        std::cout << "DEBUG: Processando flag: " << cena.getFlag() << " = " << cena.getValorFlag() << std::endl;
        personagem.setFlag(cena.getFlag(), cena.getValorFlag());
        if (cena.getFlag() == "PERDE_ENERGIA") {
            personagem.receberDano(cena.getValorFlag());
        }
    }

    // Adiciona itens da cena
    for (const auto& item : cena.getItens()) {
        std::cout << "DEBUG: Adicionando item: " << item.getNome() << std::endl;
        personagem.adicionarItem(item);
    }

    // Verifica se e cena de teste de sorte
    if (cena.hasTesteSorte()) {
        std::cout << "DEBUG: Processando teste de sorte automatico na cena " << numeroCena << std::endl;
        processarTesteSorte(cena.getCenaSucessoSorte(), cena.getCenaFalhaSorte());
        return;
    }

    if (cena.isCenaMonstro()) {
        std::cout << "DEBUG: Entrando em cena de monstro!" << std::endl;
        Monstro monstro = cena.getMonstro();
        std::cout << "DEBUG: Monstro nome: " << monstro.getNome() << std::endl;
        Interface::mostrarTelaCombate(personagem, monstro);
        combate(monstro);
    }
    else {
        bool continuarCena = true;
        while (continuarCena) {
            Interface::mostrarTelaJogo(cena.getTexto(), cena.getOpcoes());

            std::cout << "\n---------------------------------\n";
            std::cout << "MENU GLOBAL:\n";
            std::cout << "1. Escolher opcao da cena\n";
            std::cout << "2. Ver inventario\n";
            std::cout << "3. Salvar jogo\n";
            std::cout << "4. Sair do jogo\n";
            std::cout << "Escolha: ";

            int menuEscolha = Interface::lerEntrada(1, 4);

            switch (menuEscolha) {
            case 1: // Escolher opcao da cena
            {
                int escolha = Interface::lerEntrada(1, cena.getOpcoes().size());
                int proxCena = cena.getOpcoes()[escolha - 1].first;

            

                salvarJogo();
                executarCena(proxCena);
                continuarCena = false;
            }
            break;

            case 2: // Ver inventario
                Interface::mostrarTelaInventario(personagem);
                break;

            case 3: // Salvar jogo
                salvarJogo();
                std::cout << "Jogo salvo com sucesso!\n";
                Interface::pausar();
                break;

            case 4: // Sair do jogo
                std::cout << "Saindo do jogo...\n";
                exit(0);
                break;
            }
        }
    }
}

// --------------------------------------------------
// Gerencia o combate com um monstro
// --------------------------------------------------
void JogoManager::combate(Monstro& monstro) {
    std::cout << "INICIANDO COMBATE contra " << monstro.getNome() << "!\n";
    Interface::pausar();

    while (personagem.estaVivo() && !monstro.estaDerrotado()) {
        Interface::limparTela();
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

        // Opcoes de combate
        std::cout << "OPCOES DE COMBATE:\n";
        std::cout << "1. Atacar\n";
        std::cout << "2. Usar Sorte\n";
        std::cout << "3. Fugir\n";
        std::cout << "Escolha (1-3): ";

        int escolha = Interface::lerEntrada(1, 3);

        if (escolha == 1) {
            // Ataque normal
            int ataqueJogador = personagem.calcularAtaque();
            int ataqueMonstro = monstro.calcularAtaque();

            std::cout << "\n--- RODADA DE COMBATE ---\n";
            std::cout << "Seu ataque: " << ataqueJogador << std::endl;
            std::cout << "Ataque do " << monstro.getNome() << ": " << ataqueMonstro << std::endl;

            if (ataqueJogador > ataqueMonstro) {
                monstro.receberDano(2);
                std::cout << "Voce acertou! " << monstro.getNome() << " perde 2 de energia.\n";
                std::cout << "Energia do " << monstro.getNome() << ": " << monstro.getEnergia() << "\n";
            }
            else if (ataqueMonstro > ataqueJogador) {
                personagem.receberDano(2);
                std::cout << monstro.getNome() << " acertou voce! Voce perde 2 de energia.\n";
                std::cout << "Sua energia: " << personagem.getEnergia() << "/" << personagem.getEnergiaMaxima() << "\n";
            }
            else {
                std::cout << "Ambos erraram os ataques!\n";
            }
        }
        else if (escolha == 2) {
            // Usar sorte
            if (personagem.getSorte() > 0) {
                std::cout << "\n--- TESTANDO SORTE NO COMBATE ---\n";
                std::cout << "Sua sorte atual: " << personagem.getSorte() << "\n";

                personagem.usarSorte();
                if (personagem.testarSorte()) {
                    monstro.receberDano(4);
                    std::cout << "Sorte critica! " << monstro.getNome() << " perde 4 de energia!\n";
                    std::cout << "Energia do " << monstro.getNome() << ": " << monstro.getEnergia() << "\n";
                }
                else {
                    std::cout << "Falha na sorte! Nenhum dano extra.\n";
                }
                std::cout << "Sorte apos uso: " << personagem.getSorte() << "\n";
            }
            else {
                std::cout << "Sem pontos de sorte suficientes!\n";
            }
        }
        else if (escolha == 3) {
            // Fugir
            std::cout << "\n--- TENTATIVA DE FUGA ---\n";
            if (personagem.testarSorte()) {
                std::cout << "Fuga bem-sucedida! Voce escapou do combate.\n";
                Interface::pausar();
                executarCena(monstro.getCenaDerrota());
                return;
            }
            else {
                std::cout << "Falha na fuga! O " << monstro.getNome() << " te alcanca.\n";
                personagem.receberDano(2);
                std::cout << "Voce perde 2 de energia durante a fuga falha!\n";
            }
        }

        // Verifica fim do combate
        if (monstro.estaDerrotado()) {
            std::cout << "\n=== VOCE DERROTOU " << monstro.getNome() << "! ===\n";

            // Recompensas
            if (monstro.getTesouro() > 0) {
                std::cout << "Voce encontrou " << monstro.getTesouro() << " de tesouro!\n";
                personagem.setTesouro(personagem.getTesouro() + monstro.getTesouro());
            }
            if (monstro.getTemItem()) {
                std::cout << "Voce obteve: " << monstro.getItem().getNome() << "\n";
                personagem.adicionarItem(monstro.getItem());
            }
            if (monstro.getProvisoes() > 0) {
                std::cout << "Voce encontrou " << monstro.getProvisoes() << " provisao(oes)!\n";
                // Adicionar sistema de provisoes depois
            }

            Interface::pausar();
            executarCena(monstro.getCenaVitoria());
            return;
        }

        if (!personagem.estaVivo()) {
            std::cout << "\n=== VOCE FOI DERROTADO! ===\n";
            Interface::pausar();
            executarCena(monstro.getCenaDerrota());
            return;
        }

        Interface::pausar();
    }
}

// --------------------------------------------------
// Processa teste de sorte
// --------------------------------------------------
void JogoManager::processarTesteSorte(int cenaSucesso, int cenaFalha) {
    Interface::limparTela();
    std::cout << "=== TESTE DE SORTE ===\n\n";
    std::cout << "Sorte atual: " << personagem.getSorte() << "\n\n";
    std::cout << "Testando sorte...\n";

    if (personagem.testarSorte()) {
        std::cout << "Sucesso! A sorte esta ao seu lado!\n";
        Interface::pausar();
        executarCena(cenaSucesso);
    }
    else {
        std::cout << "Falha! A sorte nao estava com voce.\n";
        Interface::pausar();
        executarCena(cenaFalha);
    }
    personagem.usarSorte();
}

// --------------------------------------------------
// Carrega o jogo salvo
// --------------------------------------------------
void JogoManager::carregarJogo() {
    std::ifstream arquivo("savegame.dat");
    if (!arquivo.is_open()) {
        std::cout << "Nenhum jogo salvo encontrado!\n";
        Interface::pausar();
        return;
    }

    // Implementar carregamento completo
    std::cout << "Jogo carregado com sucesso!\n";
    arquivo.close();
    Interface::pausar();
    executarCena(cenaAtual);
}

// --------------------------------------------------
// Salva o jogo atual
// --------------------------------------------------
void JogoManager::salvarJogo() {
    std::ofstream arquivo("savegame.dat");
    if (!arquivo.is_open()) {
        std::cout << "Erro ao salvar o jogo!\n";
        return;
    }

    // Implementar salvamento completo
    arquivo << "SAVE_DATA\n";
    arquivo.close();
    jogoSalvo = true;
}