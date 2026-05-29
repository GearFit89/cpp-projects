#include <iostream> // For console I/O
#include <unordered_map> // For storage
#include <variant>
#include <memory> 
#include "Card.hpp"
using UnoCard = unique_ptr<Card>;// For flexible types
#include <string> // For text handling
#include <sstream> // For conversion
#include <optional> // For safer return values
#include "Hand.hpp"
#include "Deck.hpp"
using GameValue =  variant<int,  string>; // Define variant type
using namespace  std;

class Hand {
 public:
 isPlayer bool;
 vector<UnoCard> cards;
 UnoCard cardSelected;


};