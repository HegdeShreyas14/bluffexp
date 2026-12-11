#pragma once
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
