// Joanna Beaty
// CIS 142 Programming Assignment 8
// December 8, 2026


#include <iostream>
#include <vector> // for using vectors
#include <string> // for using strings
#include <cstdlib> // rand() and srand()
#include <ctime> // seeding rng
#include <fstream> // for saving/loading

using namespace std; // omits need for std prefix

string getRandomGender() { // seeds rng and returns a random gender
    return (rand() % 2 == 0) ? "male" : "female";
}

class Animal { // base class for all the animals
protected:
    string species; // species name
    string gender; // gender
    int age; // age in months

public:
    Animal(string species, string gender, int initialAge = 0) // constructor initializes species, gender, and age
        : species(species), gender(gender), age(initialAge) {}

    virtual ~Animal() {} // destructor for cleaning up

    virtual string getType() const = 0; // eturns class type for saving/loading

    void growOlder() { // function for aging animals
        age++;
    }

    int getAge() const { return age; } // returns age
    string getGender() const { return gender; } // returns gender
    string getSpecies() const { return species; } // returns species

    virtual Animal* giveBirth() const = 0;
    virtual bool isDead() const = 0; // cheks if animal is dead (virtual)

    void printInfo() const { // prints animal's information
        cout << "Hello! I am a " << gender << " " << species << " and I am " << age << " months old.\n";
    }
};

class Mammal : public Animal { // derived class (mammal)
public:
    Mammal(string species, string gender, int initialAge = 0)
        : Animal(species, gender, initialAge) {}

    Animal* giveBirth() const {
        if (gender == "female" && age > 0 && age % 12 == 0) { // females give birth every 12 months
            return new Mammal(species, getRandomGender(), 0);
        }
        return NULL;
    }

    string getType() const {
        return "Mammal";
    }

    bool isDead() const {
        return age >= 36 || rand() % 100 < 2; // mammals die at 36 months or have a 2% chance to die randomly
    }
};

class Bird : public Animal { // derived class (bird)
public:
    Bird(string species, string gender, int initialAge = 0)
        : Animal(species, gender, initialAge) {}

    Animal* giveBirth() const {
        if (gender == "female" && age > 0 && age % 9 == 0) { // birds give birth every 9 months
            return new Bird(species, getRandomGender(), 0);
        }
        return NULL;
    }

    string getType() const {
        return "Bird";
    }

    bool isDead() const {
        return age >= 30 || rand() % 100 < 2; // birds die at 30 months or have a 2% chance to die randomly
    }
};

class Fish : public Animal { // derived class (fish)
public:
    Fish(string species, string gender, int initialAge = 0)
        : Animal(species, gender, initialAge) {}

    Animal* giveBirth() const {
        if (gender == "female" && age > 0 && age % 6 == 0) { // fish give birth every 6 months
            return new Fish(species, getRandomGender(), 0);
        }
        return NULL;
    }

    string getType() const {
        return "Fish";
    }

    bool isDead() const {
        return age >= 24 || rand() % 100 < 2; // fish die at 24 months or have a 2% chance to die randomly
    }
};

class Ark { // base class for ark
private:
    vector<Animal*> animals; // stores animals
    vector<string> speciesList; // tracks species present on the ark
    int monthsPassed; // stores number of months passed in simulation
    static const int MAX_ANIMALS = 50; // sets max amount of animals

    bool hasMaleOfSpecies(const string& speciesName) const { // check if there is a male of the same species
        for (size_t i = 0; i < animals.size(); ++i) {
            if (animals[i]->getSpecies() == speciesName && animals[i]->getGender() == "male") {
                return true;
            }
        }
        return false;
    }

public:
    Ark() : monthsPassed(0) {
        speciesList.push_back("lemming"); // adds species to species list
        speciesList.push_back("shrew"); // adds species to species list
        speciesList.push_back("hummingbird"); // adds species to species list
        speciesList.push_back("burrowing owl"); // adds species to species list
        speciesList.push_back("goby"); // adds species to species list
        speciesList.push_back("minnow"); // adds species to species list

        addAnimal(new Mammal("lemming", "female")); // adds inital mammals to ark
        addAnimal(new Mammal("lemming", "male")); // adds inital mammals to ark
        addAnimal(new Mammal("shrew", "female")); // adds inital mammals to ark
        addAnimal(new Mammal("shrew", "male")); // adds inital mammals to ark

        addAnimal(new Bird("hummingbird", "female")); // adds inital birds to ark
        addAnimal(new Bird("hummingbird", "male")); // adds inital birds to ark
        addAnimal(new Bird("burrowing owl", "female")); // adds inital birds to ark
        addAnimal(new Bird("burrowing owl", "male")); // adds inital birds to ark

        addAnimal(new Fish("goby", "female")); // adds inital fishies to ark
        addAnimal(new Fish("goby", "male")); // adds inital fishies to ark
        addAnimal(new Fish("minnow", "female")); // adds inital fishies to ark
        addAnimal(new Fish("minnow", "male")); // adds inital fishies to ark
    }

    ~Ark() { // deestroctor to clean up memory
        for (size_t i = 0; i < animals.size(); ++i) {
            delete animals[i];
        }
        animals.clear();
    }

    bool addAnimal(Animal* animal) { // adds animal to ark if space is available, otherwise deletes new animal
        if (animals.size() >= MAX_ANIMALS) {
            delete animal;
            return false;
        }
        animals.push_back(animal);
        return true;
    }
    
    int getMonthsPassed() const { // returns number of months passed so far
        return monthsPassed;
    }

    void passMonth() { // simulates passing of month (ages animals, allows for births and deaths)
        monthsPassed++;

        for (size_t i = 0; i < animals.size(); ) { // ages animals and checks for deaths
            animals[i]->growOlder();

            if (animals[i]->isDead()) {
                cout << "Rest in Pepperonis: A " << animals[i]->getGender() << " " 
                     << animals[i]->getSpecies() << " (age " 
                     << animals[i]->getAge() << " months) has kicked the bucket.\n";
                delete animals[i];
                animals.erase(animals.begin() + i); 
            } else {
                ++i;
            }
        }

        vector<Animal*> newBorns;

        for (size_t i = 0; i < animals.size(); ++i) {
            
            if (animals.size() + newBorns.size() < MAX_ANIMALS && // only allows birth if space exists & a male exists of same species
                hasMaleOfSpecies(animals[i]->getSpecies())) {
                
                Animal* baby = animals[i]->giveBirth();
                if (baby != NULL) {
                    newBorns.push_back(baby);
                }
            }
        }

        for (size_t i = 0; i < newBorns.size(); ++i) { // adds newborn
            addAnimal(newBorns[i]);
        }

        if (animals.size() == MAX_ANIMALS) {
            cout << "Ayy whaddaya tryin ta do, crazy? Ain't no more animals allowed on my ark! Fuggedaboutit!\n"; // print message if ark is full
        }
    }


    void printInventory() const { // prints inventory of all animals on ark
        cout << "\n------ Animal Inventory (" << animals.size() << " total) ------\n";
        for (size_t i = 0; i < animals.size(); ++i) {
            cout << "Animal #" << (i + 1) << ": ";
            animals[i]->printInfo();
        }
    }

    bool areAnyExtinct(string& extinctSpecies) const { // checks if any species has gone extinct
        for (size_t s = 0; s < speciesList.size(); ++s) {
            int count = 0;
            for (size_t i = 0; i < animals.size(); ++i) {
                if (animals[i]->getSpecies() == speciesList[s]) {
                    count++;
                }
            }
            if (count == 0) {
                extinctSpecies = speciesList[s]; // adds extinct species to string
                return true;
            }
        }
        return false;
    }

    bool saveGame(const string& filename = "ark_save.txt") const { // saves the game
        ofstream outFile(filename); // opens file for writing
        if (!outFile.is_open()) {
            return false;
        }

        outFile << monthsPassed << endl; // saves number of months passed
        outFile << animals.size() << endl; // saves number of animals currently on ark

        for (size_t i = 0; i < animals.size(); ++i) { // saves each animal's details
            outFile << animals[i]->getType() << "|"
                    << animals[i]->getSpecies() << "|"
                    << animals[i]->getGender() << "|"
                    << animals[i]->getAge() << "\n";
        }

        outFile.close(); // closes file
        return true;   
}
    bool loadGame(const string& filename = "ark_save.txt") { // loads the game
        ifstream inFile(filename); // opens file for reading
        if (!inFile.is_open()) {
            return false;
        }

        int loadedMonths = 0; // stores loaded months
        size_t loadedAnimalCount = 0; // stores loaded animal count
        if (!(inFile >> loadedMonths) || !(inFile >> loadedAnimalCount)) {
            inFile.close();
            return false;
        }
        inFile.ignore(10000, '\n'); // clear new line
        
            for (size_t i = 0; i < animals.size(); ++i) { // cleans up animals before loading new ones
            delete animals[i];
        }
        animals.clear();

        monthsPassed = loadedMonths;

        for (size_t i = 0; i < loadedAnimalCount; ++i) { // loads each animal's details
            string type, species, gender, ageStr;
            if (!getline(inFile, type, '|') ||
                !getline(inFile, species, '|') ||
                !getline(inFile, gender, '|') ||
                !getline(inFile, ageStr)) {
                break;
            }

            int age = atoi(ageStr.c_str());

            if (type == "Mammal") {
                addAnimal(new Mammal(species, gender, age));
            } else if (type == "Bird") {
                addAnimal(new Bird(species, gender, age));
            } else if (type == "Fish") {
                addAnimal(new Fish(species, gender, age));
            }
        }
        
        inFile.close();
        return true;
    }
};


int main() {
    srand(static_cast<unsigned int>(time(NULL)));

    Ark davesArk; // creates dave's ark object
    int choice = 0;
    const int WINNING_MONTHS = 36; // sets win condition (36 months)

    while (true) {
        cout << "\nWelcome to Sleazy Dave's Ark of Tiny Animals!\n"; // welcome!
        cout << "You have been on MY ark for " << davesArk.getMonthsPassed() << " months.\n";
        cout << "Would you like to:\n";
        cout << "1 - Let a month pass you by\n"; // option 1 (pass month)
        cout << "2 - Check out my little runts\n"; // option 2 (print inventory)
        cout << "3 - Save my spot on the ark\n"; // option 3 (save game)"
        cout << "4 - Load a saved ark\n"; // option 4 (load game)
        cout << "5 - Getouttahere\n"; // option 5 (exit)
        cout << "Choice: ";
        cin >> choice; // gets user's input

        if (choice == 1) {
            davesArk.passMonth(); // chouce 1
            string extinctSpecies;
            if (davesArk.areAnyExtinct(extinctSpecies)) {
                cout << "GAME OVAH! Da " << extinctSpecies << "'s are all gone, bozo!\n"; // print if species go extinct
                cout << "Sleazy Dave kicked you off HIS ark after " << davesArk.getMonthsPassed() << " months. Dork.\n";
                break;
            }
            if (davesArk.getMonthsPassed() >= WINNING_MONTHS) { // print if user survives 36 months
                cout << "Yeah, yeah, you did it. You survived " << WINNING_MONTHS << " months without killing everything.\n";
                cout << " Big deal, I had a pet goldfish that lived through the entire Reagan administration. Congrats, I guess.\n";
                break;
            }

        } else if (choice == 2) {
            davesArk.printInventory(); // choice 2
        } else if (choice == 3) {
            cout << "Algright bub, I scribbled your runts down on a napkin for ya. Don't lose it.\n"; // choice 3
            davesArk.saveGame("saved_ark.txt");
        } else if (choice == 4) {
            cout << "Well wouldya look what the cat dragged in. Here's your saved ark!\n"; // choice 4
            davesArk.loadGame("saved_ark.txt");
        } else if (choice == 5) {
            cout << "Get outta here, ya weirdo!\n"; // choice 5
            break;
        } else {
            cout << "You're kidding me. Please enter 1, 2, 3, 4, or 5.\n"; // invalid input
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    return 0;
}
