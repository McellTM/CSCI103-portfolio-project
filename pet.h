#ifndef PET_H
#define PET_H

#include <string>

// Base class for every pet. Game only ever holds a Pet*, so the
// functions that Dog and Cat handle differently are virtual.
// All stats stay between 0 and 100.
//   hunger:    0 = full, 100 = starving (game over)
//   happiness: 0 = miserable, 100 = very happy
//   energy:    0 = exhausted, 100 = fully rested
class Pet {
public:
    explicit Pet(const std::string& name = "");
    // virtual so "delete pet_" in Game runs the Dog/Cat destructor too
    virtual ~Pet();

    // accessors
    std::string getName() const;
    int getHunger() const;
    int getHappiness() const;
    int getEnergy() const;
    // "Dog" or "Cat", useful for status display and saving
    virtual std::string getType() const = 0;

    // mutator
    void setName(const std::string& name);

    // actions called by Game
    virtual void feed();
    virtual void play() = 0;     // every pet plays differently
    virtual void sleep();
    virtual void passTime();     // called once at the end of every round

protected:
    // adds amount to stat and keeps the result between 0 and 100
    void changeStat(int& stat, int amount);

    std::string name_;
    int hunger_;
    int happiness_;
    int energy_;
};

// Dogs love to play: big happiness boost, but it tires them out
// and makes them hungry faster.
class Dog : public Pet {
public:
    explicit Dog(const std::string& name = "");
    std::string getType() const override;
    void play() override;
    void passTime() override;
};

// Cats are more independent: playing helps less, but costs less
// energy, and they get hungry a bit slower.
class Cat : public Pet {
public:
    explicit Cat(const std::string& name = "");
    std::string getType() const override;
    void play() override;
    void passTime() override;
};

#endif
