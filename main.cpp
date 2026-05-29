
#define CONSTVAR1 "HI there "
#include<stack>
#include<queue>
#include<vector>
#include<iostream>
#include<string>
#include<map>

using namespace std;


 int main (){
   char peplw = 'o';
   const  char* msg = "hiaf ";
     char* ref = &peplw;

   string answer;
   stack<string> pile_answers;
   cout << CONSTVAR1;
   bool running = true;
   
   while (running){
      cin.ignore(256, '\n');
      getline(cin, answer);
      pile_answers.push(answer);
      cout <<"answer" << pile_answers.top();
   }
    return 0;
 }
 class Animal{
 private:
 string color;

   public:
   Animal(string color): color( color ){};
    void move();

   ~Animal(){
    
   }
 };
 void Animal::move(){


 };


 class Dog: public Animal{
   
 };