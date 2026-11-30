#ifndef HAND_H
#define HAND_H

#include <list>
#include <string>
#include "Card.h"
using namespace std;

class Hand {
private:
    list<Card> cards;
public:
    void add(const Card &);
    void clear();
    const list<Card> &getCards() const;
    int size() const;
    int total() const;
    bool isSoft() const;
    bool isBust() const;
    bool isBlackjack() const;
    string show(bool hideFirst=false) const;
};

#endif
