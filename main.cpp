#include <iostream>
#include <string>
#include <limits>
#include <fstream>
#include "game.h"
#include <sstream>

using namespace std;

int getChoice(int min, int max) {
  string line;
  int choice;
  char extra;

  while(true) {
    cout << "Enter your choice: ";

    if(!getline(cin, line)) {
      return max;
    }

    stringstream ss(line);

    if(ss >> choice && !(ss >> extra) &&
       choice >= min && choice <= max) {
      return choice;
    }

    cout << "Invalid choice. Please try again." << endl;
  }
}

void displayMainMenu() {
  cout << "\nVirtual Pet: " << endl;
  cout << "1. Adopt a new pet" << endl;
  cout << "2. Load Saved game" << endl;
  cout << "3. Quit" << endl;
}

int selectPet() {
  cout << "\nChoose your pet:" << endl;
  cout << "1. Dog" << endl;
  cout << "2. Cat" << endl;
  return getChoice(1,2);
}

string enterPetName() {
  string name;

  while(true) {
    cout << "Enter your pet's name: ";
    if(!getline(cin, name)) {
      return "";
    }

    if(name.find_first_not_of(" \t\r\n") != string::npos) {
      return name;
    }

    cout << "Please enter a valid name." << endl;
  }
}

void displayGameMenu() {
  cout << "\nPet Actions: " << endl;
  cout << "1. Feed pet" << endl;
  cout << "2. Play with pet" << endl;
  cout << "3. Put pet to sleep" << endl;
  cout << "4. Do nothing" << endl;
  cout << "5. View pet status" << endl;
  cout << "6. Save game" << endl;
  cout << "7. Quit" << endl;
}

void displayStatus(const Game& game) {
  const Pet* pet = game.getPet();
  cout << "\nPet Status: " << endl;
  cout << "Name: " << pet->getName() << endl;
  cout << "Type: " << pet->getType() << endl;
  cout << "Hunger: " << pet-> getHunger() << "/100" << endl;
  cout << "Happiness: " << pet->getHappiness() << "/100" << endl;
  cout << "Energy: " << pet->getEnergy() << "/100" << endl;
  cout << "Rounds: " << game.getRounds() << endl;
}

void saveGame(const Game& game) {
  ofstream file("save.txt");

  if(!file) {
    cout << "Unable to save game." << endl;
    return;
  }

  const Pet* pet = game.getPet();

  file << pet->getType() << endl;
  file << pet->getName() << endl;
  file << pet->getHunger() << endl;
  file << pet->getHappiness() << endl;
  file << pet->getEnergy() << endl;
  file << game.getRounds() << endl;

  file.close();

  if(!file) {
    cout << "Unable to save game." << endl;
    return;
  }

  cout << "Game saved successfully!" << endl;
}

void playGame(Game& game) {
  while(!game.isGameOver()) {
    displayGameMenu();
    int choice = getChoice(1,7);

    if(choice == 1) {
      cout << game.feed() << endl;
    }
    else if(choice == 2) {
      cout << game.play() << endl;
    }
    else if(choice == 3) {
      cout << game.sleep() << endl;
    }
    else if(choice == 4) {
      cout << game.doNothing() << endl;
    }
    else if(choice == 5) {
      displayStatus(game);
    }
    else if(choice == 6) {
      saveGame(game);
    }
    else {
      return;
    }
  }
  cout << "Game over!" << endl;
}
    
int main() {
  while(true) {
    displayMainMenu();
    int choice = getChoice(1,3);

    if(choice == 1) {
      int petType = selectPet();
      string name = enterPetName();
      if(name.empty()) {
        break;
    }

      Pet* pet;

      if(petType == 1) {
        pet = new Dog(name);
      }
      else {
        pet = new Cat(name);
      }

      Game game(pet);

      cout << "You adopted a " << pet->getType()
           << " named " << pet->getName() << endl;

      playGame(game);
    }
    else if(choice == 2) {
      cout << "Loading saved game..." << endl;
    }
    else {
      cout << "Goodbye!" << endl;
      break;
    }
  }
  return 0;
}
