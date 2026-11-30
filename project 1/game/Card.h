#ifndef CARD_H
#define CARD_H

#include <string>
#include <map>
using namespace std;

class Card {
private:
    int rank;
    char suit;
    static map<int,string> rankNames;
    static map<char,string> suitNames;
public:
    Card();
    Card(int,char);
    int getRank() const;
    char getSuit() const;
    int value() const;
    bool isAce() const;
    string name() const;
    string shortName() const;
    bool operator<(const Card &) const;
    bool operator==(const Card &) const;
};

#endif
