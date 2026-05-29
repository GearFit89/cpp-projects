
#include "log.cpp"
#include<string>
#include<memory>

using namespace std;

class Card{
    protected:
   
     auto state;
        string id;
        char faceVal;
        char color;

   public:

   Card(char initColor, char initFaceVal);
   int virtual action(){
    


        return 1;
    }
    void virtual moveCenter (){
        debugLog(id+" was moved to the center");
    }
     void virtual moveToPlayerHand (string deckId){
        debugLog(id+" was moved to "+deckId+" hand");
    }
     void virtual moveToDeck (string deckId){
        debugLog(id+" was moved to "+deckId+" deck");
    }
     void virtual moveToDiscard (string deckId){
        debugLog(id+" was moved to "+deckId+" discard");
    }
    void virtual whileMoving(){
        debugLog(id+" is being moved");
    }
    void virtual moveEnd(){
        debugLog(id+" finished moving");
    }
    void virtual onClick(){
        debugLog(id+" was clicked");
    }
     void virtual onHover(){
        debugLog(id+" was hovered over");
    }
     void virtual onHoverEnd(){
        debugLog(id+" is no longer being hovered over");
    }
     void virtual onDrag(){
        debugLog(id+" is being dragged");
    }
     void virtual onDrop(){
        debugLog(id+" was dropped");
    }
     void virtual onDoubleClick(){
        debugLog(id+" was double clicked");
    }
     void virtual onRightClick(){
        debugLog(id+" was right clicked");
    }
     void virtual onMouseDown(){
        debugLog(id+" mouse down");
    }
     void virtual onMouseUp(){
        debugLog(id+" mouse up");
     }
     void virtual onUserSelect(){
        debugLog(id+" was selected by the user");
     }
     void virtual onUserDeselect(){
        debugLog(id+" was deselected by the user");
     } 
     void moveTo(int x, int y){
        debugLog(id+" is moving to ("+to_string(x)+", "+to_string(y)+")");
     }
     void virtual onMoveStart(){
        debugLog(id+" started moving");
     }
      void virtual onMoveEnd(){
        debugLog(id+" ended moving");
     }

  virtual  ~Card(){
        debugLog(id+" This card was destroyed");

    }

};