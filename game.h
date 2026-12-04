#ifndef GAME_H
#define GAME_H

#include <string>
#include "pet.h"

class Game {
public:
    // pet created with new
    explicit Game(Pet* pet);
    // deletes the pet whith destrcutor
    ~Game();

    //  action to returns a message for main.cpp to print.
    std::string feed();
    std::string petname(const std::string& name );
    std::string play(); 
    std::string sleep();
    std::string doNothing();

    // accessors let main.cpp display the current game information.
    const Pet* getPet() const;
    int getRounds() const;
 
    // game is over when hunger is over 100
    bool isGameOver() const;
    // stop copying so two Game objects cant try to delete the same pet.
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

private:
    // avances time after a successful action or lack of 
    void nextRound();
    Pet* pet_;   // points to selected Dog or Cat.
    int rounds_;  // number of completed rounds.
};

#endif