#include <iostream>
#include <string>
#include <limits>
#include <fstream>

using namespace std;

int getChoice(int min, int max) {
  int choice;

  while(true) {
    cout << "Enter your choice: " << endl;

    if (cin >> choice && choice >= min && choice <= max) {
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      return choice;
    }

    cout << "Invalid choice. Please try again." << endl;

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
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
    getline(cin, name);

    if(name.find_first_not_of(" \t\r\n") != string::npos) {
      return name;
    }

    cout << "Please enter a valid name." << endl;
  }
}

int main() {
  while (true) {
    displayMainMenu();
    int choice = getChoice(1,3);

    if(choice == 1) {
      int petType = selectPet();
      string name = enterPetName();

      if(petType == 1) {
        cout << "You adopted a dog named " << name << endl;
      }

      else {
        cout << "You adopted a cat named " << name << endl;
      }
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

  
