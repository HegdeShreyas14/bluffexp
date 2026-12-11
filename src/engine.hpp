#pragma once
#include "game.hpp"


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
