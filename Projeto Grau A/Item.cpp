#include "Item.h"

Item::Item(const std::string& n, const std::string& t, bool combate, int fa, int dano)
    : nome(n), tipo(t), usavelCombate(combate), bonusFA(fa), bonusDano(dano) {
}   

Item::Item() {

}