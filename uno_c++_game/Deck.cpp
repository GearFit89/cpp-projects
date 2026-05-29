#include"Deck.hpp"
#include<unordered_map>
#include<functional>
#include<fstream> 

#include <string>
#include<vector>
#include <algorithm> // Include for the swap function
#include <random> // Include for high-quality random number generation
#include <memory> // Include for unique_ptr support
#include <ctime> // Include to seed the random engine with time
#include "log.cpp"
#include "Card.hpp"
#include "wildCard.hpp"
#include "reverseCard.hpp"
#include "skipCard.hpp"
#include <nlohmann/json.hpp> // Includes the main JSON header file
using json = nlohmann::json; // Creates a convenient alias for the library
using namespace std;
using UnoCard = unique_ptr<Card>;

// this section creates the deck
//it may be changed for use of making other decks
// the json file + any other card files that extends the card class + this file +  game_logic.cpp is all needed to change the game or cards

unordered_map<char, function<UnoCard()>> cardFactory;



    // 4. Populate the map using Lambda functions "[]() { ... }"
     cardFactory['s'] = []() { return make_unique<SkipCard>(); };

void Deck::create(string filePath){
    ifstream reader(filePath);
    

    json unoConfig;
    reader  >> unoConfig;
 name = unoConfig["deck_name"];
 cardCount = unoConfig["total_cards"];
for (const auto& [cardType, cards]: unoConfig["cards"].items()) {
    for (const string& color : unoConfig["colors"]){
        for(const auto& [value, number] : cards.items()){
            if(cardType == "numbered"){
                
                addNumberCards(number, color.at(0), value);
            }else{
                addCards(number, color.at(0), value);
            }
        }
        
    }
};

    isCreated = true;
    debugLog("Deck is now created")
    
};
void Deck::addNumberCards(int num, char color, char value) {
    for (int i = 0; i < num; ++i) {
        UnoCard newCard = make_unique<Card>(color, value);
        cards.push_back(move(newCard));
    }
    return;
}
void Deck::addCards(int num, char color, char value) {
    for (int i = 0; i < num; ++i) {
        UnoCard newCard = cardFactory[value]();
        cards.push_back(move(newCard));
    }
    return;
};
int Deck::draw(int num, vector<UnoCard>& cards_draw ){
    
   //this sets the size before the loop to stop the vector from reallacoting its self

    cards_draw.reserve(cards_draw.size() + num);

    for(int i=0; i < num; i++){
        if(cards.empty()) break;
        UnoCard lastCard = move(cards.back());
       cards.pop_back();
      cards_draw.push_back(move(lastCard));
    };
    if(cards_draw.empty()) return -1;
  return 1;
}
int Deck::shuffle( vector<UnoCard>& deck) { // Define function taking vector by reference
    if (deck.empty()) { // Check if the deck is empty to avoid errors
        return -1; // Exit if there is nothing to shuffle
    } // End of safety check

     mt19937 generator(static_cast<unsigned int>( time(nullptr))); // Initialize Mersenne Twister engine with current time

    for (size_t i = deck.size() - 1; i > 0; --i) { // Start from the last element and move backwards
         uniform_int_distribution<size_t> distribution(0, i); // Create a distribution range from 0 to current index i
        size_t j = distribution(generator); // Pick a random index j within the valid range
        
         swap(deck[i], deck[j]); // Swap the element at i with the element at the random index j
    } // End of shuffle loop
    return 1;
} // End of function
int Deck::restart(){
    if(cards.empty())return -1;
    discarded.clear();
    cards.clear();
    create();
    return 1;
}
