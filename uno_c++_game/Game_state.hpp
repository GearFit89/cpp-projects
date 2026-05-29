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
class GameState { // Wrap state in a class for better organization
private: // Hide the data from direct global access
     unordered_map< string, GameValue> data; // The actual storage map
     vector<unique_ptr<Hand>> turns;
public: // Public interface
    static GameState& getInstance() { // Static method to access the same state everywhere
        static GameState instance; // Created once, persists for the whole program
        return instance; // Return the single instance
    } // End of singleton access

    template <typename T> // Template for getting values
    bool get(const  string& key, T& outValue) { // Returns true on success
        auto it = data.find(key); // Look for the key
        if (it != data.end()) { // If the key is found
            if (const T* val =  get_if<T>(&it->second)) { // Try to get value as type T
                outValue = *val; // Extract the value
                return true; // Return success
            } // End type check
        } // End find check
        return false; // Return failure if key missing or type mismatch
    } // End get function
template <typename T> // Template for the type you want to find
T* get_ptr(const string& key, T*) { // Returns a raw pointer to the data
    auto it = data.find(key); // Look for the key in the map
    if (it != data.end()) { // If the key exists
        if (auto* valPtr = get_if<T>(&it->second)) { // Check if the variant holds type T
            // If T is a unique_ptr, we want the address of the object IT points to
            // This is a "pointer to a pointer" check
            return valPtr->get(); // Return the raw memory address
        } // End type check
    } // End find check
    return nullptr; 
} // End get_ptr function
void incrby(string key, int by){
    auto foundKey;
    get(key, foundKey);
    int foundKey += by;
    set(key, foundKey);

}
    void set(const  string& key, GameValue value) { // Update or insert values
        data[key] = value; // Store the variant in the map
    } // End set function
    void deal(auto& state){  
         Deck* deck = get_ptr<auto>("deck");

        for(int i=0; i < playerNum; i++){
            UnoCard cards = deck->draw(7);
            auto hand = make_unique<Hand>();
            turns.push_back(   hand);
            hand->addCards(cards);

         

        }
        UnoCard  card = deck->draw(1) ;
        card.moveCenter();
        set("center_card", card.getDisplay());


    }
    void displayCenterCard(){
        UnoCard center;
        get_ptr<UnoCard> ("center_card", center);
        cout << "\nCenter card is: " << center.getDisplay();
    }
    draw(unique_ptr<Hand>& target, vector<UnoCard> cardsTOAdd){
          hand->addCards(cardsTOAdd);
          Deck* deck = get_ptr("deck");
        deck->draw(cardsTOAdd);

    }
}; // End of GameState class

// Helper function for user input
 string askUser(const  string& question) { // Pass question by reference
     cout << question << " "; // Print question to user
     string response; // Create string for response
     getline( cin >>  ws, response);
     if(response.at(0) ==  'q'){
        int* isGameRunning = -1;
        set("game_running", isGameRunning);
        return;
     } // Read line, skipping leading whitespace
    return response; // Return the user's string
} // End askUser function

namespace Uno { // Game logic namespace
    void initGame() { // Setup the initial state
        
Deck UnoDeck;
        auto& state = GameState::getInstance(); // Get the state instance
        
        state.set("cardNum", 0); // Initialize card count
         unique_ptr<Deck> unoDeck=  make_unique<Deck>();
          
        state.set("deck",unoDeck );
        UnoDeck->create("./card_data.json");
        
         string input = askUser("How many players?"); // Get raw input string
        try { // Prepare for potential conversion errors
            int playerNum =  stoi(input); // Convert string to integer
            state.set("playerNum", playerNum); // Store converted integer
        } catch (...) { // Catch errors if user enters non-numeric text
             cerr << "Invalid number! Defaulting to 2." <<  endl; // Warn user
            state.set("playerNum", 2); // Set default value
        } // End try-catch
        UnoCard startHand;
     
     state.set("current_player_num", 0);
     state.set("game_running", 1);
     int* isGameRunning = state.get_ptr<int>("game_running");
       while (isGameRunning* == 1){
        
        int turn;
         state.get<int>("current_player_num", turn);
         unique_ptr<Hand> hand = turns.at(turn);
         hand.performTurn();
       }
       
      
    
    } // End initGame
} // End Uno namespace