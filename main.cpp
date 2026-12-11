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

// this bot only makes illegal moves , made to test the check_legality function written above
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

double arena(Bot& a , Bot& b , int rounds , std::mt19937& rng){
    std::vector<int> deck = {0,1,2};
    long long a_tot = 0;
    for(int i = 0;i <  rounds;i ++){
        std::shuffle(deck.begin() , deck.end() , rng);
        int c1 = deck[0] , c2 = deck[1];

        a_tot += play_hand(a , b, c1, c2);
        a_tot -= play_hand(b , a, c1, c2);
    }
    return (double) a_tot/(2.0* rounds);
}

int main(){
    std::mt19937 rng(42);
    CallBot caller;
    KingBot king;
    IllegalBot bad;

    std::cout<<"KingBot vs CallBot:    "<<arena(king, caller, 100000, rng)<<"\n";
    std::cout<<"IllegalBot vs CallBot: "<<arena(bad, caller, 100000, rng)<<"\n";
    std::cout<<"KingBot vs KingBot:    "<<arena(king, king, 100000, rng)<<"\n";
    return 0;
}
