#include "pet.h"

// ---------------- Pet ----------------

// every pet starts a little hungry, fairly happy, and fairly rested
Pet::Pet(const std::string& name)
    : name_(name), hunger_(30), happiness_(70), energy_(70)
{
}

Pet::~Pet()
{
}

std::string Pet::getName() const
{
    return name_;
}

int Pet::getHunger() const
{
    return hunger_;
}

int Pet::getHappiness() const
{
    return happiness_;
}

int Pet::getEnergy() const
{
    return energy_;
}

void Pet::setName(const std::string& name)
{
    name_ = name;
}

void Pet::changeStat(int& stat, int amount)
{
    stat += amount;
    if (stat < 0) {
        stat = 0;
    }
    if (stat > 100) {
        stat = 100;
    }
}

void Pet::feed()
{
    changeStat(hunger_, -30);
    changeStat(happiness_, 5);
}

void Pet::sleep()
{
    changeStat(energy_, 40);
}

// default effect of one round passing
void Pet::passTime()
{
    changeStat(hunger_, 10);
    changeStat(happiness_, -5);
    changeStat(energy_, -5);
}

// ---------------- Dog ----------------

Dog::Dog(const std::string& name) : Pet(name)
{
}

std::string Dog::getType() const
{
    return "Dog";
}

void Dog::play()
{
    changeStat(happiness_, 25);
    changeStat(energy_, -20);
    changeStat(hunger_, 10);
}

void Dog::passTime()
{
    // dogs get hungry and lonely faster than the default
    changeStat(hunger_, 12);
    changeStat(happiness_, -6);
    changeStat(energy_, -5);
}

// ---------------- Cat ----------------

Cat::Cat(const std::string& name) : Pet(name)
{
}

std::string Cat::getType() const
{
    return "Cat";
}

void Cat::play()
{
    changeStat(happiness_, 15);
    changeStat(energy_, -10);
    changeStat(hunger_, 5);
}

void Cat::passTime()
{
    // cats get hungry slower and don't mind being left alone as much
    changeStat(hunger_, 8);
    changeStat(happiness_, -3);
    changeStat(energy_, -5);
}
