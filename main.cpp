#include<algorithm>
#include<iostream>
#include<random>
#include<vector>

char card_name(int card){
    if(card == 0) return 'J';
    else if (card == 1) return 'Q';
    else return 'K';
}

int main(){
    std::mt19937 rng(42);
    int rounds = 1e6;
    std::vector<int> deck = {0,1,2};   // only J,Q,K for Kuhn's variation of poker
    int p1_avg = 0,p2_avg = 0;
    for(int i =0;i < rounds;i ++){
    std::shuffle(deck.begin() , deck.end() , rng);

    int p1 = deck[0];
    int p2 = deck[1];
    if(p1 >p2) p1_avg++;
    else p2_avg++;
    }
    if(p1_avg > p2_avg) std::cout<<"Player 1 wins with average score "<<p1_avg<<"\n";
    else std::cout<<"Player 2 wins with average score"<<p2_avg<<"\n";


    return 0;
}
