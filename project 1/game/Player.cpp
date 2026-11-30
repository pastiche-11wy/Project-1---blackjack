#include "Player.h"
using namespace std;

Player::Player(string n) {
    name=n;
}
Player::~Player() {
}
string Player::getName() const {
    return name;
}
Hand &Player::getHand() {
    return hand;
}
const Hand &Player::getHand() const {
    return hand;
}
Dealer::Dealer() : Player("Dealer") {
}
bool Dealer::wantsHit() const {
    return hand.total()<17;
}
string Dealer::showUp() const {
    return hand.show(true);
}
Gambler::Gambler(string n,int b) : Player(n) {
    bank=b;
    startBank=b;
    bet=0;
}
bool Gambler::wantsHit() const {
    return hand.total()<21;
}
int Gambler::getBank() const {
    return bank;
}
int Gambler::getBet() const {
    return bet;
}
int Gambler::getStart() const {
    return startBank;
}
bool Gambler::placeBet(int b) {
    if (b<1||b>bank) return false;
    bet=b;
    bank-=b;
    return true;
}
bool Gambler::canDouble() const {
    return hand.size()==2&&bank>=bet;
}
void Gambler::doubleBet() {
    bank-=bet;
    bet*=2;
}
void Gambler::win(int amount) {
    bank+=bet+amount;
    bet=0;
}
void Gambler::lose() {
    bet=0;
}
void Gambler::push() {
    bank+=bet;
    bet=0;
}
void Gambler::surrender() {
    bank+=bet-bet/2;
    bet=0;
}
bool Gambler::canSurrender() const {
    return hand.size()==2;
}
bool Gambler::broke() const {
    return bank<=0;
}
