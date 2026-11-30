#ifndef GAME_H
#define GAME_H

#include <string>
#include <list>
#include <map>
#include <set>
#include <queue>
#include <functional>
#include "Deck.h"
#include "Player.h"
using namespace std;

struct Round {
    int num;
    string player;
    int bet;
    int pTotal;
    int dTotal;
    string result;
    int net;
};
class Game {
private:
    Deck deck;
    Dealer dealer;
    list<Round> history;
    map<string,int> results;
    priority_queue<int> bigWins;
    multimap<int,string,greater<int>> leaders;
    map<char,string> menu;
    int roundNum;
    void line() const;
    string readLine() const;
    int readInt(string,int,int) const;
    char readChoice(string,const set<char> &) const;
    void showMenu() const;
    void showRules() const;
    void playSession();
    bool playRound(Gambler &);
    void deal(Gambler &);
    void showTable(const Gambler &,bool) const;
    int playerTurn(Gambler &);
    void dealerTurn();
    string settle(Gambler &,int);
    void record(const Gambler &,string,int,int);
    void endRound(Gambler &);
    void showSession(const Gambler &) const;
    void showStats() const;
    void showHistory() const;
    void showLeaders() const;
    void showDeck() const;
public:
    Game();
    void run();
};

#endif
