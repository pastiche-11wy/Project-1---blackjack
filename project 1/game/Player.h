#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Hand.h"
using namespace std;

class Player {
protected:
    string name;
    Hand hand;
public:
    Player(string);
    virtual ~Player();
    string getName() const;
    Hand &getHand();
    const Hand &getHand() const;
    virtual bool wantsHit() const=0;
};
class Dealer : public Player {
public:
    Dealer();
    bool wantsHit() const;
    string showUp() const;
};
class Gambler : public Player {
private:
    int bank;
    int bet;
    int startBank;
public:
    Gambler(string,int);
    bool wantsHit() const;
    int getBank() const;
    int getBet() const;
    int getStart() const;
    bool placeBet(int);
    bool canDouble() const;
    void doubleBet();
    void win(int);
    void lose();
    void push();
    void surrender();
    bool canSurrender() const;
    bool broke() const;
};

#endif
