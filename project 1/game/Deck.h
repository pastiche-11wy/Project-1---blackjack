#ifndef DECK_H
#define DECK_H

#include <deque>
#include <stack>
#include <queue>
#include <set>
#include <list>
#include "Card.h"
using namespace std;

class Deck {
private:
    deque<Card> cards;
    stack<Card> drawPile;
    queue<Card> discardPile;
    set<Card> dealt;
    void fillPile();
public:
    Deck();
    void build();
    void shuffle();
    Card draw();
    void discard(const list<Card> &);
    bool needsShuffle() const;
    void reshuffle();
    bool verify() const;
    int left() const;
    int discarded() const;
    int dealtCount() const;
};

#endif
