#include "Game_state.hpp"
#include "log.cpp"
#include<string>
#include<memory>
#include "Card.hpp"
using namespace std;
 void Card::Card(char initColor, char initFaceVal):faceVal( initFaceVal), color( initColor){
         debugLog("created card: "+color+ faceVal);
         int cardNum;
        
        state = gameState.getInstance();
        state.incrby("cardNum", 1);

         id = to_string(cardNum);
         id+= color;
         id += faceVal;

    };
    
string Card::getDisplay(){
        string display = color;
        display+= faceVal;
        return "["+display+"] "
}
int Card::action(){
        state.incrby("current_player_num", 1);
}
