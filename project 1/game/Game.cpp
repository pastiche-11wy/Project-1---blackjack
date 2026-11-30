#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <iterator>
#include <deque>
#include "Game.h"
using namespace std;

Game::Game() {
    roundNum=0;
    menu={{'P',"play a session"},{'R',"rules"},{'S',"statistics"},{'H',"history of rounds"},{'L',"leaderboard"},{'D',"deck info"},{'Q',"quit"}};
    results={{"blackjack",0},{"win",0},{"lose",0},{"push",0},{"bust",0},{"surrender",0}};
}
void Game::line() const {
    cout << string(50,'-') << endl;
}
string Game::readLine() const {
    string s;
    if (!getline(cin,s)) return "";
    s.erase(remove_if(s.begin(),s.end(),[](char c){return c==' '||c=='\t'||c=='\r';}),s.end());
    return s;
}
int Game::readInt(string prompt,int lo,int hi) const {
    while (true) {
        cout << prompt;
        string s=readLine();
        if (!cin) return lo;
        stringstream ss(s);
        int n;
        char extra;
        if (s.empty()||!(ss >> n)||ss >> extra) {
            cout << "  not a number, try again" << endl;
            continue;
        }
        if (n<lo||n>hi) {
            cout << "  must be from " << lo << " to " << hi << endl;
            continue;
        }
        return n;
    }
}
char Game::readChoice(string prompt,const set<char> &valid) const {
    while (true) {
        cout << prompt;
        string s=readLine();
        if (!cin) {
            if (valid.count('Q')) return 'Q';
            if (valid.count('N')) return 'N';
            return 'S';
        }
        if (s.size()==1) {
            char c=toupper(s[0]);
            if (valid.find(c)!=valid.end()) return c;
        }
        cout << "  invalid choice, options are:";
        for (set<char>::const_iterator it=valid.begin();it!=valid.end();it++) cout << " " << *it;
        cout << endl;
    }
}
void Game::run() {
    cout << endl << "        BLACKJACK" << endl;
    if (!deck.verify()) {
        cout << "deck error" << endl;
        return;
    }
    set<char> keys;
    for (map<char,string>::const_iterator it=menu.begin();it!=menu.end();it++) keys.insert(it->first);
    char c=' ';
    while (c!='Q') {
        showMenu();
        c=readChoice("choice: ",keys);
        if (c=='P') playSession();
        else if (c=='R') showRules();
        else if (c=='S') showStats();
        else if (c=='H') showHistory();
        else if (c=='L') showLeaders();
        else if (c=='D') showDeck();
    }
    cout << "goodbye" << endl;
}
void Game::showMenu() const {
    line();
    for (map<char,string>::const_iterator it=menu.begin();it!=menu.end();it++) cout << "  " << it->first << " - " << it->second << endl;
    line();
}
void Game::showRules() const {
    line();
    cout << "RULES" << endl;
    cout << "- game objective: get closer to 21 than the dealer, going over 21 means defeat" << endl;
    cout << "- 2 to 10 count as their number, J Q K count as 10" << endl;
    cout << "- ace counts as either 1 or 11" << endl;
    cout << "- you and the dealer get 2 cards, one dealer card is face down" << endl;
    cout << "- H hit takes a card, S stand ends your turn" << endl;
    cout << "- D double down: only on the first 2 cards, bet is doubled," << endl;
    cout << "  you get one more card" << endl;
    cout << "- F surrender: only on the first 2 cards, you give up the hand" << endl;
    cout << "  and get half of the bet back" << endl;
    cout << "- over 21 is a bust - you lose" << endl;
    cout << "- dealer hits until 17 or more" << endl;
    cout << "- blackjack (ace + 10 card on first 2 cards) pays 3:2" << endl;
    cout << "- normal win pays 1:1, equal totals is a push (bet returned)" << endl;
    cout << "- session ends when you cash out or run out of money(we'd prefer the second option)" << endl;
    cout << "- if you're caught counting cards, we'll have to remove you from our casino" << endl;
}
void Game::playSession() {
    line();
    cout << "player name: ";
    string name;
    getline(cin,name);
    if (name.empty()) name="Player";
    int start=readInt("starting bank (10-1000): ",10,1000);
    Gambler g(name,start);
    bool again=true;
    while (again&&!g.broke()) again=playRound(g);
    if (g.broke()) cout << g.getName() << " is out of money" << endl;
    leaders.insert(make_pair(g.getBank()-g.getStart(),g.getName()));
    showSession(g);
}
bool Game::playRound(Gambler &g) {
    line();
    cout << g.getName() << ", bank: " << g.getBank() << endl;
    int bet=readInt("bet (0 to cash out): ",0,g.getBank());
    if (bet==0) return false;
    g.placeBet(bet);
    roundNum++;
    if (deck.needsShuffle()) {
        cout << "  shuffling the deck..." << endl;
        deck.reshuffle();
    }
    deal(g);
    showTable(g,true);
    bool natural=g.getHand().isBlackjack()||dealer.getHand().isBlackjack();
    if (g.getHand().isBlackjack()) cout << "you have blackjack!" << endl;
    if (dealer.getHand().isBlackjack()) cout << "dealer checks the hidden card... dealer has blackjack" << endl;
    int outcome=0;
    if (!natural) outcome=playerTurn(g);
    if (outcome==0&&!natural) dealerTurn();
    settle(g,outcome);
    endRound(g);
    cout << "cards left in deck: " << deck.left() << endl;
    if (g.broke()) return false;
    set<char> yn={'Y','N'};
    return readChoice("next round? (Y/N): ",yn)=='Y';
}
void Game::deal(Gambler &g) {
    for (int i=0;i<2;i++) {
        g.getHand().add(deck.draw());
        dealer.getHand().add(deck.draw());
    }
}
void Game::showTable(const Gambler &g,bool hide) const {
    if (hide) cout << "dealer: " << dealer.showUp() << endl;
    else cout << "dealer: " << dealer.getHand().show() << endl;
    cout << setw(6) << left << "you" << ": " << g.getHand().show() << "   bet: " << g.getBet() << endl;
}
int Game::playerTurn(Gambler &g) {
    while (true) {
        Hand &h=g.getHand();
        if (h.isBust()) {
            cout << "bust!" << endl;
            return 1;
        }
        if (h.total()==21) {
            cout << "21, standing" << endl;
            return 0;
        }
        set<char> acts={'H','S'};
        string prompt="H - hit, S - stand";
        if (g.canDouble()) {
            acts.insert('D');
            prompt+=", D - double";
        }
        if (g.canSurrender()) {
            acts.insert('F');
            prompt+=", F - surrender";
        }
        char c=readChoice(prompt+": ",acts);
        if (c=='S') return 0;
        if (c=='F') return 2;
        Card card=deck.draw();
        cout << "you draw " << card.name() << endl;
        if (c=='D') {
            g.doubleBet();
            h.add(card);
            showTable(g,true);
            if (h.isBust()) {
                cout << "bust!" << endl;
                return 1;
            }
            return 0;
        }
        h.add(card);
        showTable(g,true);
    }
}
void Game::dealerTurn() {
    cout << "dealer turns the hidden card" << endl;
    cout << "dealer: " << dealer.getHand().show() << endl;
    while (dealer.wantsHit()) {
        Card c=deck.draw();
        dealer.getHand().add(c);
        cout << "dealer hits " << c.name() << ": " << dealer.getHand().show() << endl;
    }
    if (dealer.getHand().isBust()) cout << "dealer busts" << endl;
    else cout << "dealer stands" << endl;
}
string Game::settle(Gambler &g,int outcome) {
    const Hand &p=g.getHand();
    const Hand &d=dealer.getHand();
    int bet=g.getBet();
    string res;
    int net=0;
    showTable(g,false);
    if (outcome==2) {
        res="surrender";
        net=-(bet/2);
        g.surrender();
    } else if (outcome==1) {
        res="bust";
        net=-bet;
        g.lose();
    } else if (p.isBlackjack()&&d.isBlackjack()) {
        res="push";
        g.push();
    } else if (p.isBlackjack()) {
        res="blackjack";
        net=bet*3/2;
        g.win(net);
    } else if (d.isBlackjack()) {
        res="lose";
        net=-bet;
        g.lose();
    } else if (d.isBust()||p.total()>d.total()) {
        res="win";
        net=bet;
        g.win(net);
    } else if (p.total()<d.total()) {
        res="lose";
        net=-bet;
        g.lose();
    } else {
        res="push";
        g.push();
    }
    if (res=="blackjack") cout << "BLACKJACK! you win " << net << endl;
    else if (res=="win") cout << "you win " << net << endl;
    else if (res=="push") cout << "push, bet returned" << endl;
    else if (res=="surrender") cout << "you surrender, half of the bet returned (" << bet+net << ")" << endl;
    else cout << "you lose " << -net << endl;
    cout << "bank: " << g.getBank() << endl;
    record(g,res,net,bet);
    return res;
}
void Game::record(const Gambler &g,string res,int net,int bet) {
    Round r;
    r.num=roundNum;
    r.player=g.getName();
    r.bet=bet;
    r.pTotal=g.getHand().total();
    r.dTotal=dealer.getHand().total();
    r.result=res;
    r.net=net;
    history.push_back(r);
    results[res]++;
    if (net>0) bigWins.push(net);
}
void Game::endRound(Gambler &g) {
    deck.discard(g.getHand().getCards());
    deck.discard(dealer.getHand().getCards());
    g.getHand().clear();
    dealer.getHand().clear();
}
void Game::showSession(const Gambler &g) const {
    line();
    int diff=g.getBank()-g.getStart();
    cout << "session over for " << g.getName() << endl;
    cout << "start: " << g.getStart() << "  end: " << g.getBank() << "  ";
    if (diff>=0) cout << "won " << diff << endl;
    else cout << "lost " << -diff << endl;
    string n=g.getName();
    int played=count_if(history.begin(),history.end(),[&n](const Round &r){return r.player==n;});
    int won=count_if(history.begin(),history.end(),[&n](const Round &r){return r.player==n&&r.net>0;});
    cout << "rounds: " << played << "  won: " << won;
    if (played>0) cout << "  (" << won*100/played << "%)";
    cout << endl;
}
void Game::showDeck() const {
    line();
    cout << "DECK" << endl;
    cout << "  cards in draw pile: " << deck.left() << endl;
    cout << "  cards in discard:   " << deck.discarded() << endl;
    cout << "  dealt since shuffle: " << deck.dealtCount() << endl;
    cout << "  reshuffle happens when fewer than 15 cards are left" << endl;
}
void Game::showStats() const {
    line();
    if (history.empty()) {
        cout << "no rounds played yet" << endl;
        return;
    }
    cout << "STATISTICS (" << history.size() << " rounds)" << endl;
    for (map<string,int>::const_iterator it=results.begin();it!=results.end();it++) cout << "  " << setw(10) << left << it->first << it->second << endl;
    deque<int> nets;
    for (list<Round>::const_iterator it=history.begin();it!=history.end();it++) nets.push_back(it->net);
    sort(nets.begin(),nets.end());
    cout << "  worst round: " << *min_element(nets.begin(),nets.end()) << endl;
    cout << "  best round:  " << *max_element(nets.begin(),nets.end()) << endl;
    cout << "  median:      " << nets[nets.size()/2] << endl;
    int busts=count_if(history.begin(),history.end(),[](const Round &r){return r.pTotal>21;});
    cout << "  player busts: " << busts << endl;
    int totalBet=0;
    map<string,int> perPlayer;
    for (list<Round>::const_iterator it=history.begin();it!=history.end();it++) {
        totalBet+=it->bet;
        perPlayer[it->player]+=it->net;
    }
    cout << "  average bet: " << totalBet/static_cast<int>(history.size()) << endl;
    int wins=results.find("win")->second+results.find("blackjack")->second;
    cout << "  win rate:    " << wins*100/static_cast<int>(history.size()) << "%" << endl;
    cout << "  net by player:" << endl;
    for (map<string,int>::const_iterator it=perPlayer.begin();it!=perPlayer.end();it++) cout << "    " << setw(12) << left << it->first << it->second << endl;
    priority_queue<int> top=bigWins;
    cout << "  top wins:";
    for (int i=0;i<3&&!top.empty();i++) {
        cout << " " << top.top();
        top.pop();
    }
    if (bigWins.empty()) cout << " none";
    cout << endl;
}
void Game::showHistory() const {
    line();
    if (history.empty()) {
        cout << "no rounds played yet" << endl;
        return;
    }
    cout << "LAST ROUNDS (newest first)" << endl;
    cout << right << setw(4) << "#" << setw(10) << "player" << setw(6) << "you" << setw(8) << "dealer" << setw(6) << "bet" << setw(11) << "result" << setw(6) << "net" << endl;
    int shown=0;
    for (list<Round>::const_reverse_iterator it=history.rbegin();it!=history.rend()&&shown<10;it++,shown++) {
        cout << right << setw(4) << it->num << setw(10) << it->player.substr(0,9) << setw(6) << it->pTotal << setw(8) << it->dTotal << setw(6) << it->bet << setw(11) << it->result << setw(6) << it->net << endl;
    }
}
void Game::showLeaders() const {
    line();
    if (leaders.empty()) {
        cout << "no finished sessions yet" << endl;
        return;
    }
    cout << "LEADERBOARD (money won in a session)" << endl;
    int place=1;
    for_each(leaders.begin(),leaders.end(),[&place](const pair<const int,string> &p){
        cout << "  " << place++ << ". " << setw(12) << left << p.second << p.first << endl;
    });
}
