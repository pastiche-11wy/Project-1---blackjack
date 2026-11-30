#include "Card.h"
using namespace std;

map<int,string> Card::rankNames={{1,"Ace"},{2,"Two"},{3,"Three"},{4,"Four"},{5,"Five"},{6,"Six"},{7,"Seven"},{8,"Eight"},{9,"Nine"},{10,"Ten"},{11,"Jack"},{12,"Queen"},{13,"King"}};
map<char,string> Card::suitNames={{'C',"Clubs"},{'D',"Diamonds"},{'H',"Hearts"},{'S',"Spades"}};
Card::Card() {
    rank=1;
    suit='S';
}
Card::Card(int r,char s) {
    rank=r;
    suit=s;
}
int Card::getRank() const {
    return rank;
}
char Card::getSuit() const {
    return suit;
}
int Card::value() const {
    if (rank==1) return 11;
    if (rank>10) return 10;
    return rank;
}
bool Card::isAce() const {
    return rank==1;
}
string Card::name() const {
    map<int,string>::const_iterator r=rankNames.find(rank);
    map<char,string>::const_iterator s=suitNames.find(suit);
    return r->second+" of "+s->second;
}
string Card::shortName() const {
    string r;
    if (rank==1) r="A";
    else if (rank==11) r="J";
    else if (rank==12) r="Q";
    else if (rank==13) r="K";
    else r=to_string(rank);
    return r+suit;
}
bool Card::operator<(const Card &c) const {
    if (suit!=c.suit) return suit<c.suit;
    return rank<c.rank;
}
bool Card::operator==(const Card &c) const {
    return rank==c.rank&&suit==c.suit;
}
