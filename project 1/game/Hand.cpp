#include <algorithm>
#include <numeric>
#include "Hand.h"
using namespace std;

void Hand::add(const Card &c) {
    cards.push_back(c);
}
void Hand::clear() {
    cards.clear();
}
const list<Card> &Hand::getCards() const {
    return cards;
}
int Hand::size() const {
    return cards.size();
}
int Hand::total() const {
    int sum=accumulate(cards.begin(),cards.end(),0,[](int s,const Card &c){return s+c.value();});
    int aces=count_if(cards.begin(),cards.end(),[](const Card &c){return c.isAce();});
    while (sum>21&&aces>0) {
        sum-=10;
        aces--;
    }
    return sum;
}
bool Hand::isSoft() const {
    int hard=0;
    for (list<Card>::const_iterator it=cards.begin();it!=cards.end();it++) hard+=it->isAce()?1:it->value();
    bool hasAce=find_if(cards.begin(),cards.end(),[](const Card &c){return c.isAce();})!=cards.end();
    return hasAce&&hard+10<=21;
}
bool Hand::isBust() const {
    return total()>21;
}
bool Hand::isBlackjack() const {
    return cards.size()==2&&total()==21;
}
string Hand::show(bool hideFirst) const {
    string s;
    bool first=true;
    for (list<Card>::const_iterator it=cards.begin();it!=cards.end();it++) {
        if (first&&hideFirst) s+="[??] ";
        else s+="["+it->shortName()+"] ";
        first=false;
    }
    if (hideFirst) return s;
    s+="= "+to_string(total());
    if (isSoft()) s+=" (soft)";
    return s;
}
