#pragma once
#include<algorithm>
#include<vector>
#include<random>
#include "engine.hpp"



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
