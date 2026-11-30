#include <algorithm>
#include <random>
#include <chrono>
#include <iterator>
#include "Deck.h"
using namespace std;

Deck::Deck() {
    build();
    shuffle();
}
void Deck::build() {
    char suits[]={'C','D','H','S'};
    cards.clear();
    for (int s=0;s<4;s++) {
        for (int r=1;r<=13;r++) cards.push_back(Card(r,suits[s]));
    }
}
void Deck::shuffle() {
    unsigned seed=static_cast<unsigned>(chrono::system_clock::now().time_since_epoch().count());
    std::shuffle(cards.begin(),cards.end(),default_random_engine(seed));
    fillPile();
}
void Deck::fillPile() {
    while (!drawPile.empty()) drawPile.pop();
    for (deque<Card>::const_iterator it=cards.begin();it!=cards.end();it++) drawPile.push(*it);
    dealt.clear();
}
Card Deck::draw() {
    if (drawPile.empty()) reshuffle();
    Card c=drawPile.top();
    drawPile.pop();
    dealt.insert(c);
    return c;
}
void Deck::discard(const list<Card> &hand) {
    for (list<Card>::const_iterator it=hand.begin();it!=hand.end();it++) discardPile.push(*it);
}
bool Deck::needsShuffle() const {
    return drawPile.size()<15;
}
void Deck::reshuffle() {
    cards.clear();
    while (!discardPile.empty()) {
        cards.push_back(discardPile.front());
        discardPile.pop();
    }
    while (!drawPile.empty()) {
        cards.push_back(drawPile.top());
        drawPile.pop();
    }
    shuffle();
}
bool Deck::verify() const {
    if (cards.size()!=52) return false;
    deque<Card> sorted;
    copy(cards.begin(),cards.end(),back_inserter(sorted));
    sort(sorted.begin(),sorted.end());
    if (adjacent_find(sorted.begin(),sorted.end())!=sorted.end()) return false;
    return binary_search(sorted.begin(),sorted.end(),Card(1,'S'));
}
int Deck::left() const {
    return drawPile.size();
}
int Deck::discarded() const {
    return discardPile.size();
}
int Deck::dealtCount() const {
    return dealt.size();
}
