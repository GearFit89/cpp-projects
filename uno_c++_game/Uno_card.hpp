#include "Card.hpp"


namespace uno{
    class UnoCard : public Card{
        public:
        UnoCard(char initColor, char initFaceVal):Card(initColor, initFaceVal){};
        int action() override {
            debugLog(id+" action was called");
            return 1;
        }
    };
   void onMoveCenter() override {
       
    }   
    int action() override {
        debugLog(id+" UnoCard action was called");
        return 1;
    }
}