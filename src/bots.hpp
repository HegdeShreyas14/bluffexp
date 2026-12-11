#pragma once
#include "game.hpp"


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
