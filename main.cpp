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

int main() {
  while (true) {
    displayMainMenu();
    int choice = getChoice(1,3);

    if(choice == 1) {
      cout << "Adopting a new pet..." << endl;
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

  
