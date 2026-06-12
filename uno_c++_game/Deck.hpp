
#include<vector>
#include"Card.hpp"
#include<memory>
#include<string>
using namespace std;
using UnoCard = unique_ptr<Card>;

class Deck{
    protected:
    bool isCreated;
    string name;
    int cardCount;
    vector<unique_ptr<Card>> cards;
    vector<unique_ptr<Card>> discarded;
    void addCards(int num, char color, char value);
    int  addNumberCards(int num, char color, char value);
    public:
    void draw(int drawNum, vector<UnoCard>& cards_draw  );
    void deal();
    void create();
    void shuffle();
    void restart();
    



};
