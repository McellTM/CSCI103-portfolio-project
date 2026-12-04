#include "game.h"
#include <stdexcept>

// initializer list 
Game::Game(Pet* pet): pet_(pet), rounds_(0)
{
    if (pet_ == nullptr) {
        throw std::invalid_argument("Please adopt a pet");
    }
}

// Matches: ~Game();
Game::~Game()
{
    // pet's virtual destructor
    delete pet_;
}


std::string Game::petname(const std::string& name)
{
    // reject empty names
    if (name.find_first_not_of(" \t\n\r") == std::string::npos) {
        return "Please enter a name for your pet ";
    }

    // Pet object to store its new name
    pet_->setName(name);

    // return and display pet's name 
    return "Here is " + pet_->getName() + "!";
}

// std::string feed();
std::string Game::feed()
{
    if (isGameOver()) {
        return "The game is over.";
    }

    if (pet_->getHunger() == 0) {
        return pet_->getName() + " is already full";
    }

    // lower hunger using Person 1's Pet function after feeding
    pet_->feed();

    // feeding takes one round
    nextRound();

    return pet_->getName()+ " is fed.";
}

// std::string play();
std::string Game::play()
{
    if (isGameOver()) {
        return "game is over.";
    }

    if (pet_->getEnergy() < 20) {
        return pet_->getName() + " needs to sleep before playing.";
    }

    if (pet_->getHunger() >= 80) {
        return pet_->getName() + " needs food before playing.";
    }

    // Calls the Dog or Cat version of play().
    pet_->play();

    nextRound();

    return pet_->getName() + " is content with playing";
}

// std::string sleep();
std::string Game::sleep()
{
    if (isGameOver()) {
        return "game is over.";
    }

    // function to increases the pet's energy
    pet_->sleep();

    // time still passes while the pet rests.
    nextRound();

    return pet_->getName() + " is rested.";
}

// std::string doNothing();
std::string Game::doNothing()
{
    if (isGameOver()) {
        return " game is over.";
    }

    // next round  without feeding, playing, or sleeping.
    nextRound();
    return "a round has passed";
}



// void nextRound();
//  Game should decide when time passes.
void Game::nextRound()
{
    rounds_++;
    //  how hunger, happiness, and energy change as time passes.
    pet_->passTime();
}

//const Pet* getPet() const;
const Pet* Game::getPet() const
{
    return pet_;
}

// int getRounds() const;
int Game::getRounds() const
{
    return rounds_;
}

// bool isGameOver() const;
bool Game::isGameOver() const
{
    return pet_->getHunger() >= 100;
}