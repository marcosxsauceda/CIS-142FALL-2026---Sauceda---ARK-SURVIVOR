//CIS 142 assignment 10
//Marcos Sauceda
//12/5/2026
//Description : Noah's Ark Game ("ARK SURVIVOR")
//Features I added to make the game more interesting, plus the requirements of the assignment:
//50 animal ark capacity (births stop when capacity is reached)
// Surving 36 months triggers the user to win but an immediate "Game Over" if any species goes extinct or can no longer reproduce (missing all males or all females).
//- Goldfish lifespan is 25 months and sharks is 26 months (they die of old age).
//- Random natural disasters (storm, disease, animal escape attempts) each with a 20% chance each month from the beginning:
//   Each  disaster removes at most 1 member from each class (mammal, bird, fish) that has more than three members.
//   Each disaster can only remove an animal if there are two or more of that same species and sex to prevent automatic game loss.
//- Difficulty mode based on starting food supply counts:
//   Easy: 30 feedings, Normal: 20 feedings, Hard: 15 feedings
//-Going more than 2 months without feeding kills 25% of the ark population.
//- "Lighten the Load" option once feedings drop to two remaining: dumpa 30% of each species overboard while keeping at least one breeding pair and allows a "free" feed of the ark for that month.
//- Random food spoilage (15% chance per month) reduces total feeding count by one and prompts player to choose if they want to sacrifice one animal (with a maximum four spoilage sacrifices per game).
//- When food runs out (0 feedings remain) the player gets 1 total shortage sacrifice even if they haven't used all four of their alloted sacrifices
// - Save and load game data using a .txt file saved to the directory.
//- Play again prompt upon winning or losing a game.

//include the required streams
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <algorithm>
#include <functional>
using namespace std;


// start with the base class "Animal"

class Animal
{
    //use  protected so the derived classes can pull them directly 
protected:
    string species;
    string sex;
    int cycle;
    int age;

public:
    //basic constructor for the animal
   
    Animal(string sp, string sx, int interval, int a = 0)
    {
        species = sp;
        sex = sx;
        cycle = interval;
        age = a;
    }

    // make a virtual destructor that points to the derived classes for the animals to mae sure the destructor can run first to make sure when the delete
    //is called there aren't big memory leaks
    virtual ~Animal() {}

    //age the animal by one month
    void ageOneMonth()
    {
        age++;
    }

    //getters for species, sex and age
    //use comst at the ends here to make sure the compiler knows they are read only and can't be accidentally changed
    string getSpecies() const
    {
        return species;
    }

    string getSex() const
    {
        return sex;
    }

    int getAge() const
    {
        return age;
    }

    //returns the virtual classes for each animal class as "mammal", "bird" or "fish"
    virtual string getCategory() const = 0;

    //default "-1" means no age limit but later overridden for goldfish and sharks
    virtual int getMaxAge() const
    {
        return -1;
    }
//check if the age limit/lifespan for an animal has been reached
    bool isTooOld() const
    {
        int maxAge = getMaxAge();
        return (maxAge != -1 && age >= maxAge);
    }
//check if female animal is old enough to reproduce
    bool canReproduce() const
    {
        if (sex == "female" && age > 0 && (age % cycle == 0))
        {
            return true;
        }
        return false;
    }
//virtual function that makes sure each class briths the right type of baby animal
    virtual Animal* giveBirth() = 0;
//print the birth info for the list/population inventory 
    void print(int index) const
    {
        cout << "Animal #" << index << ": I am a " << sex << " " << species << ", " << age << " months old" << endl;
    }
};


// make the derived classes mammal, fish, and bird

class Mammal : public Animal
{
public:
//mmake ammals breed every twelve months
    Mammal(string sp, string sx, int a = 0) : Animal(sp, sx, 12, a) {}

    string getCategory() const
    {
        return "mammal";
    }

    Animal* giveBirth()
    {
        string babySex = (rand() % 2 == 0) ? "male" : "female";
        return new Mammal(species, babySex, 0);
    }
};

class Fish : public Animal
{
public:
//make fish breed every six months
    Fish(string sp, string sx, int a = 0) : Animal(sp, sx, 6, a) {}

    string getCategory() const
    {
        return "fish";
    }

    //make goldfish and sharks only live 25 months and 26 months respectively
    int getMaxAge() const
    {
        if (species == "goldfish")
        {
            return 25;
        }
        else if (species == "shark")
        {
            return 26;
        }
        return -1;
    }
//randomly selected whether birth is male or female and return pointer
    Animal* giveBirth()
    {
        string babySex = (rand() % 2 == 0) ? "male" : "female";
        return new Fish(species, babySex, 0);
    }
};

class Bird : public Animal
{
public:
//make birds breed every nine months
    Bird(string sp, string sx, int a = 0) : Animal(sp, sx, 9, a) {}

    string getCategory() const
    {
        return "bird";
    }
//randomly pick male or female as baby return a pointer
    Animal* giveBirth()
    {
        string babySex = (rand() % 2 == 0) ? "male" : "female";
        return new Bird(species, babySex, 0);
    }
};


//make the ark class to manage the game and ark population

class Ark
{
private:
    int months;
    int monthsSinceFed;
    int feedsRemaining;
    int spoilageSacrificesRemaining;
    bool usedShortageSacrifice;
    bool lightenedLoad;
    const int MAX_CAPACITY = 50;
    vector<Animal*> animals;
    vector<string> allSpecies = {"cat", "dog", "goldfish", "shark", "eagle", "parakeet"};
    vector<string> allCategories = {"mammal", "bird", "fish"};

    //free the dynamic animal pointers so there aren't any big memory leaks
    void clearAnimals()
    {
        for (int i = 0; i < animals.size(); i++)
        {
            delete animals[i];
        }
        animals.clear();
    }

    //create the derived class from a species name for saving the game
    //since the save file is just a .txt, use a factory helper to make sure the pointer returned
    //matches the derived class object

    Animal* createAnimal(string sp, string sx, int age)
    {
        if (sp == "cat" || sp == "dog")
        {
            return new Mammal(sp, sx, age);
        }
        else if (sp == "goldfish" || sp == "shark")
        {
            return new Fish(sp, sx, age);
        }
        else if (sp == "eagle" || sp == "parakeet")
        {
            return new Bird(sp, sx, age);
        }
        return nullptr;
    }

    //set up the 12 animals the ark sarts out with and reset the population numbers using .push_back to 
    //place objects into new container and manage volume needs
    void initializeAnimals(int startingFeeds)
    {
        clearAnimals();
        months = 0;
        monthsSinceFed = 0;
        feedsRemaining = startingFeeds;
        spoilageSacrificesRemaining = 4;
        usedShortageSacrifice = false;
        lightenedLoad = false;

        animals.push_back(new Mammal("cat", "male", 0));
        animals.push_back(new Mammal("cat", "female", 0));
        animals.push_back(new Mammal("dog", "male", 0));
        animals.push_back(new Mammal("dog", "female", 0));

        animals.push_back(new Fish("goldfish", "male", 0));
        animals.push_back(new Fish("goldfish", "female", 0));
        animals.push_back(new Fish("shark", "male", 0));
        animals.push_back(new Fish("shark", "female", 0));

        animals.push_back(new Bird("eagle", "male", 0));
        animals.push_back(new Bird("eagle", "female", 0));
        animals.push_back(new Bird("parakeet", "male", 0));
        animals.push_back(new Bird("parakeet", "female", 0));
    }

    //make a count how many animals are the same species and sex
    int countSpeciesSex(string sp, string sx) const
    {
        int count = 0;
        for (int i = 0; i < animals.size(); i++)
        {
            if (animals[i]->getSpecies() == sp && animals[i]->getSex() == sx)
            {
                count++;
            }
        }
        return count;
    }

    //"lighten the load" option - kill off/eliminate 30% of each species while keeping at least one breeding couple
    void lightenTheLoad()
    {
        cout << endl << "* LIGHTENING THE LOAD *" << endl;
        int totalRemoved = 0;

        //find all andimals of the species and count males and females
        for (int s = 0; s < allSpecies.size(); s++)
        {
            string sp = allSpecies[s];
            vector<int> indices;
            int males = 0;
            int females = 0;


            for (int i = 0; i < animals.size(); i++)
            {
                if (animals[i]->getSpecies() == sp)
                {
                    indices.push_back(i);
                    if (animals[i]->getSex() == "male")
                    {
                        males++;
                    }
                    else
                    {
                        females++;
                    }
                }
            }

            int targetRemove = static_cast<int>(indices.size() * 0.30);
            //multiplying by .30 gives a decimal so the static_int<cast> cuts off the decimal to give an integer of animals to eliminate
            if (targetRemove == 0)
            {
                continue;
            }

            //shuffle indices so removals are random. 
            //this is called a "Fisher Yates shuffle" gives each animal an equal chance of being selected and avoids duplication
            for (int i = indices.size() - 1; i > 0; i--)
            {
                int j = rand() % (i + 1);
                swap(indices[i], indices[j]);
            }

            //pick whether to eliminate animals while keeping at least one male and one female / breeding pair
            vector<int> toDelete;
            for (int i = 0; i < indices.size() && toDelete.size() < targetRemove; i++)
            {
                int idx = indices[i];
                if (animals[idx]->getSex() == "male" && males > 1)
                {
                    males--;
                    toDelete.push_back(idx);
                }
                else if (animals[idx]->getSex() == "female" && females > 1)
                {
                    females--;
                    toDelete.push_back(idx);
                }
            }

             //sort the indices in order using greater<int>() before erasing the so deleting from
            //highest index down to lowest keeps the othes from shifting
            sort(toDelete.begin(), toDelete.end(), greater<int>());
            for (int i = 0; i < toDelete.size(); i++)
            {
                int removeIdx = toDelete[i];
                delete animals[removeIdx];
                animals.erase(animals.begin() + removeIdx);
                totalRemoved++;
            }

            if (toDelete.size() > 0)
            {
                cout << " - sent to their watery grave " << toDelete.size() << " " << sp << "(s)." << endl;
            }
        }

        if (totalRemoved == 0)
        {
            cout << " - No animals could be sent overboard without causing species extinction." << endl;
        }
        else
        {
            cout << "Animals sent to a watery grave: " << totalRemoved << " animals. The ark is fed for this month!" << endl;
        }
    }

    //prompt the player to sacrifice one animal to feed the rest during spoilage
    bool promptSacrifice()
    {
        if (animals.size() == 0)
        {
            monthsSinceFed++;
            return false;
        }

        char sacChoice;
        cout << "Would you like to sacrifice 1 animal to feed the rest of the ark? (y/n): ";
        cin >> sacChoice;

        if (sacChoice == 'y' || sacChoice == 'Y')
        {
            checkInventory();
            int pick = 0;

            while (true)
            {
                cout << "Enter the animal # to sacrifice (1 to " << animals.size() << "): ";
                cin >> pick;

                //if the user enters a letter instead of a number, the cin fails here, so cin goes into a fail, clear() fixes the error
                //ignore() throws away the leftover bad characters so it doesn't infinite loop on itself
                if (!cin || pick < 1 || pick > animals.size())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid. Try again." << endl;
                }
                else
                {
                    break;
                }
            }

            int removeIdx = pick - 1;
            cout << "Sacrificed " << animals[removeIdx]->getSex() << " "
                 << animals[removeIdx]->getSpecies() << " to feed the ark." << endl;
            delete animals[removeIdx];
            animals.erase(animals.begin() + removeIdx);
            monthsSinceFed = 0;
            return true;
        }
        else
        {
            monthsSinceFed++;
            cout << "No animal sacrificed. Animals have gone " << monthsSinceFed << " months without food." << endl;
            return false;
        }
    }

    //use void to take goldfish and sharks that have died of old age out of population and loops backward 
    //so erasing an animal doesn't mess up the indices
    void handleOldAgeDeaths()
    {
        int goldfishDied = 0;
        int sharksDied = 0;

        for (int i = animals.size() - 1; i >= 0; i--)
        {
            if (animals[i]->isTooOld())
            {
                if (animals[i]->getSpecies() == "goldfish")
                {
                    goldfishDied++;
                }
                else if (animals[i]->getSpecies() == "shark")
                {
                    sharksDied++;
                }

                delete animals[i];
                animals.erase(animals.begin() + i);
            }
        }

        if (goldfishDied > 0)
        {
            cout << endl << "[FISH FUNERAL] " << goldfishDied << " goldfish died of old age." << endl;
        }
        if (sharksDied > 0)
        {
            cout << endl << "[FISH FUNERAL] " << sharksDied << " shark(s) died of old age." << endl;
        }
    }

    //make a handler for monthly feeding, lighten the load, spoilage, shortage sacrifice, and starvation
    void handleFeeding()
    {
        //make a random spoilage event (15% chance each month) with boolean that prevents spoilage event 
        //from occuring if there are no feedings left

        bool spoilageOccurred = (feedsRemaining > 0 && rand() % 100 < 15);

        if (spoilageOccurred)
        {
            if (feedsRemaining > 0)
            {
                feedsRemaining--;
            }

            cout << endl << "*** (Month " << months << "): FOOD SPOILAGE! ***" << endl;
            cout << "1 feeding was lost to food spoilage and you cannot use regular feed this month." << endl;
            cout << "feedings remaining: " << feedsRemaining
                 << " | months since animals were last fed: " << monthsSinceFed << endl;

            if (spoilageSacrificesRemaining > 0)
            {
                cout << "sacrifices remaining: " << spoilageSacrificesRemaining << endl;
                if (promptSacrifice())
                {
                    spoilageSacrificesRemaining--;
                }
            }
            else
            {
                monthsSinceFed++;
                cout << "you have 0 spoilage sacrifices remaining. the animals have gone "
                     << monthsSinceFed << " months without food." << endl;
            }
        }
        else if (feedsRemaining == 0)
        {
            cout << endl << "*** FOOD SHORTAGE (Month " << months << "): 0 feedings remaining! ***" << endl;
            cout << "Months since last fed: " << monthsSinceFed << endl;

            if (!usedShortageSacrifice)
            {
                cout << "(Note: You can only use ONE sacrifice when food runs out.)" << endl;
                if (promptSacrifice())
                {
                    usedShortageSacrifice = true;
                }
            }
            else
            {
                monthsSinceFed++;
                cout << "you have already used your 1 shortage sacrifice. animals have gone "
                     << monthsSinceFed << " months without food." << endl;
            }
        }
        else
        {
            bool didLighten = false;

            //offer lighten the load once feedings reach two or less remaining
            if (feedsRemaining <= 2 && !lightenedLoad)
            {
                char loadChoice;
                cout << endl << "[LOW FOOD WARNING] you only have " << feedsRemaining << " feedings remaining!" << endl;
                cout << "would you like to \"lighten the load\" (eliminate 30% of each species while keeping" << endl;
                cout << "at least 1 breeding pair) to feed the animals this month without using a feeding? (y/n): ";
                cin >> loadChoice;

                if (loadChoice == 'y' || loadChoice == 'Y')
                {
                    lightenTheLoad();
                    lightenedLoad = true;
                    monthsSinceFed = 0;
                    didLighten = true;
                }
            }

            if (!didLighten)
            {
                char feedChoice;
                cout << endl << "You have " << feedsRemaining << " feedings remaining (months since last fed: "
                     << monthsSinceFed << ")." << endl;
                cout << "would you like to feed the animals this month? (y/n): ";
                cin >> feedChoice;

                if (feedChoice == 'y' || feedChoice == 'Y')
                {
                    feedsRemaining--;
                    monthsSinceFed = 0;
                    cout << "all animals have been fed. (" << feedsRemaining << " feedings remaining)" << endl;
                }
                else
                {
                    monthsSinceFed++;
                    cout << "you skipped feeding. animals have gone " << monthsSinceFed << " month(s) without food." << endl;
                }
            }
        }

        //if animals go more than two months without eating, 25% of the population dies
        if (monthsSinceFed > 2 && animals.size() > 0)
        { 
            //convert the 25% double result into an integer
            int toRemove = static_cast<int>(animals.size() * 0.25);
            if (toRemove < 1)
            {
                toRemove = 1;
            }

            vector<int> indices;
            for (int i = 0; i < animals.size(); i++)
            {
                indices.push_back(i);
            }

            //make it such that random animals starve when starvation hits
            for (int i = indices.size() - 1; i > 0; i--)
            {
                int j = rand() % (i + 1);
                swap(indices[i], indices[j]);
            }
//resize the count to the 25% reduction and sort descending so erasing from rear is safe
            indices.resize(toRemove);
            sort(indices.begin(), indices.end(), greater<int>());

            for (int i = 0; i < indices.size(); i++)
            {
                int removeIdx = indices[i];
                delete animals[removeIdx];
                animals.erase(animals.begin() + removeIdx);
            }

            cout << "[STARVATION] The animals have gone over 2 months without food! " << toRemove << " animal(s) (25% of population) died." << endl;
        }
    }

    //random natural disaster (20% chance each month):
    //takes at most one animal per class if the population is greater than three and there are two or more of that species and sex
    void triggerRandomEvent()
    {
        string events[3] = {"storm", "disease", "animal escape attempt"};
        string chosenEvent = events[rand() % 3];

        cout << endl << "*** [DISASTER] (Month " << months << "): " << chosenEvent << "! ***" << endl;

        int totalLost = 0;

        for (int c = 0; c < allCategories.size(); c++)
        {
            string cat = allCategories[c];
            int classPop = 0;
            vector<int> eligibleIndices;

            for (int i = 0; i < animals.size(); i++)
            {
                if (animals[i]->getCategory() == cat)
                {
                    classPop++;
                    //mark an animal as eligible only if there are two or more of its species and sex
                    if (countSpeciesSex(animals[i]->getSpecies(), animals[i]->getSex()) >= 2)
                    {
                        eligibleIndices.push_back(i);
                    }
                }
            }

            if (classPop > 3 && eligibleIndices.size() > 0)
            {
                int removeIdx = eligibleIndices[rand() % eligibleIndices.size()];
                cout << " - Lost 1 " << animals[removeIdx]->getSex() << " "
                     << animals[removeIdx]->getSpecies() << " (" << cat << ", "
                     << animals[removeIdx]->getAge() << " months old)." << endl;
                delete animals[removeIdx];
                animals.erase(animals.begin() + removeIdx);
                totalLost++;
            }
        }

        if (totalLost == 0)
        {
            cout << " - the ark survived the " << chosenEvent << " with no deaths or losses" << endl;
        }
    }

    //check if any species went extinct or can no longer reproduce
    //"reason" is passed by reference & so, because a bool is already returned, passing by reference 
    //allows writing the loss directly back to the run()
    bool isGameOver(string& reason)
    {
        for (int s = 0; s < allSpecies.size(); s++)
        {
            string sp = allSpecies[s];
            int males = 0;
            int females = 0;

            for (int i = 0; i < animals.size(); i++)
            {
                if (animals[i]->getSpecies() == sp)
                {
                    if (animals[i]->getSex() == "male")
                    {
                        males++;
                    }
                    else
                    {
                        females++;
                    }
                }
            }

            if (males == 0 && females == 0)
            {
                reason = "The " + sp + " species went extinct!";
                return true;
            }
            if (males == 0 || females == 0)
            {
                reason = "The " + sp + " species can no longer reproduce!";
                return true;
            }
        }
        return false;
    }

public:
    // build constructor for the ark
    Ark(int startingFeeds = 25)
    {
        months = 0;
        monthsSinceFed = 0;
        feedsRemaining = startingFeeds;
        spoilageSacrificesRemaining = 4;
        usedShortageSacrifice = false;
        lightenedLoad = false;
        initializeAnimals(startingFeeds);
    }

    //use a destructor to clean up the memory after Ark is destroyed
    ~Ark()
    {
        clearAnimals();
    }

    //move the game forward by one month
    void advanceMonth()
    {
        months++;

        // age every animal by one month
        for (int i = 0; i < animals.size(); i++)
        {
            animals[i]->ageOneMonth();
        }

        // check for old age deaths of sharks and goldfish
        handleOldAgeDeaths();

        //use the handleFeeding for the monthly feeding prompt lighten the load spoilage and shortage and starvation
        handleFeeding();

        // make the random natural disaster occur with rand (20% chance each month)
        if (rand() % 100 < 20)
        {
            triggerRandomEvent();
        }

        //make the breeding phase, but don't let it exceed 50 animals in population
        vector<Animal*> babies;
        for (int i = 0; i < animals.size(); i++)
        {
            if (animals.size() + babies.size() >= MAX_CAPACITY)
            {
                break;
            }

            if (animals[i]->canReproduce())
            {
                //make sure at least one male of the same species is still alive
                bool hasMale = false;
                for (int m = 0; m < animals.size(); m++)
                {
                    if (animals[m]->getSpecies() == animals[i]->getSpecies() &&
                        animals[m]->getSex() == "male")
                    {
                        hasMale = true;
                        break;
                    }
                }

                if (hasMale)
                {
                    babies.push_back(animals[i]->giveBirth());
                }
            }
        }
        //use .pushback to add all the newborns into the main ark vector
        for (int i = 0; i < babies.size(); i++)
        {
            animals.push_back(babies[i]);
        }
    }

    //cout/print the current ark population 
    void checkInventory()
    {
        cout << endl << "--- ark population (" << animals.size() << "/" << MAX_CAPACITY << ") ---" << endl;
        cout << "feedings remaining: " << feedsRemaining << " | months since last fed: " << monthsSinceFed << endl;

        for (int i = 0; i < animals.size(); i++)
        {
            animals[i]->print(i + 1);
        }
    }

    //save game state to a .txt file in the directory
    bool saveGame(string filename)
    {
        ofstream outFile(filename);
        if (!outFile)
        {
            return false;
        }

        outFile << months << " " << monthsSinceFed << " " << feedsRemaining << " "
                << spoilageSacrificesRemaining << " " << usedShortageSacrifice << " " << lightenedLoad << endl;
        outFile << animals.size() << endl;

        for (int i = 0; i < animals.size(); i++)
        {
            outFile << animals[i]->getSpecies() << " "
                    << animals[i]->getSex() << " "
                    << animals[i]->getAge() << endl;
        }

        outFile.close();
        return true;
    }

    //load game state from a .txt file
    bool loadGame(string filename)
    {
        ifstream inFile(filename);
        if (!inFile)
        {
            return false;
        }

        int savedMonths = 0;
        int savedSinceFed = 0;
        int savedFeeds = 0;
        int savedSpoilageSac = 4;
        bool savedUsedSac = false;
        bool savedLightened = false;
        int count = 0;

        if (!(inFile >> savedMonths >> savedSinceFed >> savedFeeds >> savedSpoilageSac >> savedUsedSac >> savedLightened >> count))
        {
            return false;
        }
        //load the game into a temporary vector first so that if the saved file is bad/corrupt the data is just cleaned up 
        //without changing the current game 
        vector<Animal*> loadedAnimals;
        for (int i = 0; i < count; i++)
        {
            string sp, sx;
            int age;
            if (!(inFile >> sp >> sx >> age))
            {
                for (int k = 0; k < loadedAnimals.size(); k++)
                {
                    delete loadedAnimals[k];
                }
                return false;
            }

            Animal* a = createAnimal(sp, sx, age);
            if (a != nullptr)
            {
                loadedAnimals.push_back(a);
            }
        }
        //if everything loaded clean replace the current state of the game with the data from the .txt file
        clearAnimals();
        months = savedMonths;
        monthsSinceFed = savedSinceFed;
        feedsRemaining = savedFeeds;
        spoilageSacrificesRemaining = savedSpoilageSac;
        usedShortageSacrifice = savedUsedSac;
        lightenedLoad = savedLightened;
        animals = loadedAnimals;
        inFile.close();
        return true;
    }

    //main menu loop goes here - returns true if game ended in win or loss and false if the player chose to quit
    bool run()
    {
        int choice = 0;
        string saveFile = "ark_save.txt";

        while (true)
        {
            //check if the player has crossed a loss condition
            string lossReason;
            if (isGameOver(lossReason))
            {
                cout << endl << "GAME OVER AT MONTH " << months << ": " << lossReason << " GOD IS DISAPPOINTED." << endl;
                return true;
            }

            //check the condition to win the game ( 36 months with no extinct species)
            if (months >= 36)
            {
                cout << endl << "CONGRATULATIONS! you found land and won ARK SURVIVOR!" << endl;
                checkInventory();
                return true;
            }

            cout << endl;
            cout << "You have been at sea for " << months << " months. Would you like to:" << endl;
            cout << "1 - Let another month pass" << endl;
            cout << "2 - Check ark population" << endl;
            cout << "3 - Save my game" << endl;
            cout << "4 - Load my game" << endl;
            cout << "5 - Quit" << endl;
            cin >> choice;
        
            //reset the cin and remove bad input if the user enters a non number 
            if (!cin)
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input. Please enter 1 through 5." << endl;
                continue;
            }

            if (choice == 1)
            {
                advanceMonth();
            }
            else if (choice == 2)
            {
                checkInventory();
            }
            else if (choice == 3)
            {
                if (saveGame(saveFile))
                {
                    cout << "Game saved to " << saveFile << "." << endl;
                }
                else
                {
                    cout << "Error saving game." << endl;
                }
            }
            else if (choice == 4)
            {
                if (loadGame(saveFile))
                {
                    cout << "Game loaded from " << saveFile << "." << endl;
                }
                else
                {
                    cout << "Error loading game" << endl;
                }
            }
            else if (choice == 5)
            {
                cout << "\nExiting ARK SURVIVOR..." << endl;
                return false;
            }
            else
            {
                cout << "Invalid. Please enter 1 through 5." << endl;
            }
        }
    }
};


// main function goes here ///

int main()
{
    //initialize random seed
    srand(time(NULL));

    char playAgain = 'y';

    //outer loop to let the player play again if they want
    while (playAgain == 'y' || playAgain == 'Y')
    {
        int diffChoice = 0;
        int startingFeeds = 25;

        cout << endl << "                                            ||||| Welcome to ARK SURVIVOR ||||||                                          " << endl;
        cout << "\n       YOUR GOD HAS FLOODED THE WORLD, KILLING ALL LIFE UPON IT, SAVE BUT YOU AND SOME WRETCHED ANIMALS ABOARD YOUR ARK. " << endl;
        cout << "                                   THE HOPE OF LIFE ON EARTH RESTS IN YOUR SORRY HUMAN HANDS." << endl;
        cout << "\n\n                                          MANAGE YOUR RESOURCES UNTIL YOU FIND LAND." << endl;
       
        cout << "\nSelect game mode:" << endl;
        cout << "1 - Easy" << endl;
        cout << "2 - Normal" << endl;
        cout << "3 - Hard " << endl;

        //validate the difficulty they chose 
        while (true)
        {
            cout << "\n enter choice (1-3): ";
            cin >> diffChoice;

            if (!cin || diffChoice < 1 || diffChoice > 3)
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid. enter 1, 2, or 3." << endl;
            }
            else
            {
                break;
            }
        } 
        
        cout<< "\n                                              ||| GAMEPLAY: |||" << endl;
        cout<< "\n                                          [ Survive 36 months on the ark to win]" << endl; 
        cout << "           [ If the animals are not fed for three consecutive months 25 percent of the population will starve ]" << endl;
        cout << "         [ You can choose to sacrifice one animal to feed the ark if there is spoilage. You get four sacrifices ]" << endl;
        cout << "                           [ If one of the last breeding pair of any species dies you lose the game ]" << endl;
        cout<< "\n\n                                            GOOD LUCK AND GODSPEED...        " << endl;
        cout<< "           *************************************************************************************************          "  <<endl;

        //set the start feedings based on the difficulty chosen
        if (diffChoice == 1)
        {
            startingFeeds = 30;
        }
        else if (diffChoice == 2)
        {
            startingFeeds = 20;
        }
        else
        {
            startingFeeds = 15;
        }
        //start with a fresh ark population for a new round using a destructor to clean it up at the end of the loop
        Ark ark(startingFeeds);
        bool gameFinished = ark.run();

        if (!gameFinished)
        {
            break;
        }

        cout << endl << "\n                                               Would you like to play again? (y/n): ";
        cin >> playAgain;
    }

    cout << "                                                       \nThanks for playing ARK SURVIVOR! \n STAY DRY OUT THERE!" << endl;

    return 0;
}