#include<algorithm>
#include<iostream>
#include<random>
#include<vector>
#include<string>

struct GameView{
    int card;
    std::string history;
};
class Bot{
    public:
        virtual ~Bot() = default;
        virtual char act(const GameView& view) = 0; // returns k(check) , b(bet) , f(fold) or c(call)
};

bool face_bet(const std::string& hist){
    return !hist.empty() && hist.back() == 'b';
}

bool check_legality(const std::string& history , char move){
    if(face_bet(history)){
        return move == 'c' || move == 'f';
    }
    else{
        return move == 'k'|| move == 'b';
    }
}


class CallBot : public Bot{
    public:
        char act(const GameView& view) override {
            if(face_bet(view.history)) return 'c';
            else return 'k';
        }
};

// this bot only makes illegal moves , made to test the check_legality function written below
class IllegalBot: public Bot{
    public:
        char act(const GameView& view) override{
             return 'z'; // z here is some random move which is not legal
        }
};

class KingBot : public Bot{
    public:
        char act(const GameView& view) override {
            if(face_bet(view.history)){
                if(view.card == 2) return 'c';
                else return 'f';
            }
            else {
                if(view.card == 2) return 'b';
                else return 'k';
           }
        }
};

int payoff(const std::string& hist , int p1 , int p2){
    if(hist == "bf") return 1;
    if(hist == "kbf") return -1;

    int stake = 1;

    if(hist == "bc" || hist == "kbc") stake = 2;

    if(p1 > p2) return stake;
    else return -stake;
}

bool is_over(const std::string& hist){
    return hist == "kk" || hist == "bf" || hist == "bc"
        || hist == "kbf" || hist == "kbc";
}

int play_hand(Bot& bot1, Bot& bot2, int p1, int p2){
    std::string hist = "";
    char move;

    while(!is_over(hist)){
        bool p1_turn = (hist.size()%2 == 0);
        if(p1_turn) move = bot1.act({p1,hist});
        else move = bot2.act({p2,hist});

        if(!check_legality(hist , move)){
            if(p1_turn) return -1;
            else return 1;
        }
        hist += move;
    }
    return payoff(hist, p1, p2);
}


char card_name(int card){
    if(card == 0) return 'J';
    else if (card == 1) return 'Q';
    else return 'K';
}

int main(){
    std::mt19937 rng(42);
    int rounds = 1e6;
    std::vector<int> deck = {0,1,2};   // only J,Q,K for Kuhn's variation of poker
    int p1_win = 0,p2_win = 0;
    CallBot caller;
    KingBot king;
    IllegalBot bad;
    std::cout<<play_hand(bad, caller, 2, 0)<<"\n";   // -1
    std::cout<<play_hand(caller, bad, 0, 2)<<"\n";   //  1
    std::cout<<play_hand(king, caller, 2, 0)<<"\n";   // 2:  bet, call
    std::cout<<play_hand(king, caller, 0, 2)<<"\n";   // -1: check, check
    std::cout<<play_hand(caller, king, 0, 2)<<"\n";   // -2: check, bet, call
    for(int i =0;i < rounds;i ++){
    std::shuffle(deck.begin() , deck.end() , rng);

    int p1 = deck[0];
    int p2 = deck[1];
    if(p1 >p2) p1_win++;
    else p2_win++;
    }
    if(p1_win > p2_win) std::cout<<"Player 1 wins with  score "<<p1_win<<"\n";
    else std::cout<<"Player 2 wins with  score"<<p2_win<<"\n";


    return 0;
}
