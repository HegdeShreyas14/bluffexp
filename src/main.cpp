#include<iostream>
#include<random>
#include "bots.hpp"
#include "arena.hpp"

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
