
#include <iostream> // For console I/O
#include <unordered_map> // For storage
#include <variant>
#include <memory> 
#include "Card.hpp"
#include "Game_state.hpp"
using UnoCard = unique_ptr<Card>;// For flexible types
#include <string> // For text handling
#include <sstream> // For conversion
#include <optional> // For safer return values
#include "Hand.hpp"
#include "Deck.hpp"
using GameValue =  variant<int,  string>; // Define variant type
using namespace  std;


void Hand::Hand(bool is_player)isPlayer(is_player): {
    state = GameState.getInstance();

};
void Hand::addCards(vector<UnoCard>& cardsToAdd){

  for (const auto& card : cardsToAdd){
    cards.push_back(card);
  }

}
void Hand::getCards( vector<UnoCard>& varToSave){
    varToSave = cards;
};
string Hand::getDisplay(){
    string display = "\nYour cards: \n "
    for(const UnoCard& card : cards){
        display.append(card.getDisplay());
    }

}
int Hand::perFormTurn(){
    
UnoCard card_ptr = null_ptr; // the current to be played
       const string response = askUser("Select a card to play \n either type in the value [?] or the index.");
       if(currentHand->checkCard(response, card_ptr)  ){
        card_ptr-> action();
          // the defualt action 

       };
       return 1;
}