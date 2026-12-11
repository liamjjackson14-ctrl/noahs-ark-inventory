// main.cpp
// noah's ark inventory application
//
// this file has main() and all the menus. the game rules are in ark.cpp
// and the animal classes are in animal.cpp.

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Ark.h"
using namespace std;

// the file the game saves to. it shows up in the same folder as the project.
const string SAVE_FILE = "ark_save.txt";

// function prototypes
int readNumber(int low, int high);
bool askYesNo(string question);
void showTitle();
void showHelp();
int pickDifficulty();
bool playGame(Ark& ark);
void feedingMenu(Ark& ark);
void vetMenu(Ark& ark);
void guardMenu(Ark& ark);
void releaseMenu(Ark& ark);
void showGameOver(const Ark& ark);

int main()
{
    // seed the random numbers so every game is different
    srand((unsigned int)time(0));

    showTitle();

    bool keepRunning = true;
    while (keepRunning)
    {
        cout << endl << "MAIN MENU" << endl;
        cout << "1 - New game" << endl;
        cout << "2 - Load saved game" << endl;
        cout << "3 - How to play" << endl;
        cout << "4 - Exit" << endl;
        cout << "Choice: ";

        int choice = readNumber(1, 4);

        if (choice == -1 || choice == 4)
        {
            keepRunning = false;
        }
        else if (choice == 1)
        {
            int level = pickDifficulty();
            if (level == -1)
            {
                keepRunning = false;
            }
            else
            {
                Ark ark;
                ark.newGame(level);
                cout << endl << "Noah loaded two of every animal onto the ark. The rain is starting. Good luck!" << endl;
                cout << "Every species starts with just 1 male and 1 female. If a species loses all" << endl;
                cout << "of its males or all of its females, it can't have babies and you lose." << endl;
                cout << "Make it to month " << WIN_MONTH << " to win. Read the warnings above the menu each month," << endl;
                cout << "they tell you what needs doing. Pick 9 any time to see how to play." << endl;
                keepRunning = playGame(ark);
            }
        }
        else if (choice == 2)
        {
            Ark ark;
            if (ark.loadGame(SAVE_FILE))
            {
                cout << "Game loaded!" << endl;
                keepRunning = playGame(ark);
            }
        }
        else
        {
            showHelp();
        }
    }

    cout << endl << "Thanks for playing Noah's Ark!" << endl;
    return 0;
}

// reads a whole number from low to high and keeps asking until it gets one.
// returns -1 if there's no more input (so the program can end instead of looping forever).
int readNumber(int low, int high)
{
    int number;
    while (true)
    {
        cin >> number;
        if (cin.fail())
        {
            if (cin.eof())
                return -1;
            cin.clear();               // clear the error
            cin.ignore(1000, '\n');    // throw away what they typed
        }
        else
        {
            cin.ignore(1000, '\n');    // throw away anything after the number
            if (number >= low && number <= high)
                return number;
        }
        cout << "Please enter a number from " << low << " to " << high << ": ";
    }
}

// asks a yes or no question. returns true for yes.
// if there's no more input, it counts as no.
bool askYesNo(string question)
{
    string answer;
    while (true)
    {
        cout << question << " (y/n): ";
        cin >> answer;
        if (cin.fail())
            return false;
        cin.ignore(1000, '\n');

        if (answer == "y" || answer == "Y" || answer == "yes" || answer == "Yes" || answer == "YES")
            return true;
        if (answer == "n" || answer == "N" || answer == "no" || answer == "No" || answer == "NO")
            return false;
        cout << "Please type y or n." << endl;
    }
}

void showTitle()
{
    cout << "==========================================================" << endl;
    cout << "            NOAH'S ARK INVENTORY APPLICATION" << endl;
    cout << "==========================================================" << endl;
    cout << "  Keep every species alive for " << WIN_MONTH << " months on the ark." << endl;
}

void showHelp()
{
    cout << endl << "=============== HOW TO PLAY ===============" << endl;
    cout << "The flood is here. Keep every species alive for " << WIN_MONTH << " months to win." << endl;
    cout << endl;
    cout << "THE ANIMALS" << endl;
    cout << "- Otters and raccoons (mammals) have a baby every 12 months." << endl;
    cout << "- Chickens and hawks (birds) have a baby every 9 months." << endl;
    cout << "- Goldfish and piranhas (fish) have a baby every 6 months." << endl;
    cout << "A female only has a baby if she's healthy, a male of her species is" << endl;
    cout << "alive, and the ark has room (" << MAX_ANIMALS << " animals max)." << endl;
    cout << endl;
    cout << "HOW ANIMALS DIE" << endl;
    cout << "- Old age: goldfish live 30 months, chickens 34, the rest live longer." << endl;
    cout << "- Sickness: sick animals can die if you don't treat them." << endl;
    cout << "- Starvation: if the food runs out, hungry animals can starve." << endl;
    cout << "- Predators: piranhas eat goldfish (once they're 6 months old) and" << endl;
    cout << "  hawks eat chickens (once they're 9 months old)." << endl;
    cout << endl;
    cout << "YOU LOSE IF a species dies out, or if a species has no males or no" << endl;
    cout << "females left (then it can't have babies)." << endl;
    cout << endl;
    cout << "YOUR MOVES" << endl;
    cout << "4 Feeding: half rations use less food, but animals get sick more and" << endl;
    cout << "  predators hunt more." << endl;
    cout << "5 Vet care: 1 medicine cures 1 sick animal." << endl;
    cout << "6 Guard predators: build a divider for the goldfish or a coop for the" << endl;
    cout << "  chickens. It costs food, and storms can break it." << endl;
    cout << "7 Release: let a hawk fly off or put a fish in the floodwater to" << endl;
    cout << "  save food and space. Mammals and chickens (they can't fly far) have to stay." << endl;
    cout << "8 Save: saves to " << SAVE_FILE << ". Load it from the main menu." << endl;
    cout << endl;
    cout << "RANDOM EVENTS: storms, leaks, calm seas, supply crates and rainbows." << endl;
}

int pickDifficulty()
{
    cout << endl << "Choose a difficulty:" << endl;
    cout << "1 - Easy    (more food and medicine, divider and coop already built)" << endl;
    cout << "2 - Normal" << endl;
    cout << "3 - Hard    (less food, more sickness, hungrier predators)" << endl;
    cout << "Choice: ";
    return readNumber(1, 3);
}

// runs the game until it's won or lost.
// returns false if the player quit (or the input ran out), true to go
// back to the main menu.
bool playGame(Ark& ark)
{
    while (!ark.isOver())
    {
        ark.showStatus();
        cout << "You have been on the ark for " << ark.getMonth() << " months. Would you like to:" << endl;
        cout << "1 - Let another month pass" << endl;
        cout << "2 - Check inventory" << endl;
        cout << "3 - Quit" << endl;
        cout << "4 - Feeding (rations)" << endl;
        cout << "5 - Vet care" << endl;
        cout << "6 - Guard predators" << endl;
        cout << "7 - Release an animal" << endl;
        cout << "8 - Save game" << endl;
        cout << "9 - How to play" << endl;
        cout << "Choice: ";

        int choice = readNumber(1, 9);

        if (choice == -1)
        {
            return false;
        }
        else if (choice == 1)
        {
            ark.passMonth();
        }
        else if (choice == 2)
        {
            ark.showInventory();
        }
        else if (choice == 3)
        {
            if (askYesNo("Save before quitting?"))
            {
                if (ark.saveGame(SAVE_FILE))
                    cout << "Game saved to " << SAVE_FILE << "." << endl;
            }
            return false;
        }
        else if (choice == 4)
        {
            feedingMenu(ark);
        }
        else if (choice == 5)
        {
            vetMenu(ark);
        }
        else if (choice == 6)
        {
            guardMenu(ark);
        }
        else if (choice == 7)
        {
            releaseMenu(ark);
        }
        else if (choice == 8)
        {
            if (ark.saveGame(SAVE_FILE))
                cout << "Game saved to " << SAVE_FILE << "." << endl;
        }
        else if (choice == 9)
        {
            showHelp();
        }

        // a sub-menu might have hit the end of the input
        if (cin.eof())
            return false;
    }

    showGameOver(ark);
    return true;
}

void feedingMenu(Ark& ark)
{
    cout << endl << "FEEDING" << endl;
    if (ark.isHalfRations())
        cout << "Right now the animals are on half rations." << endl;
    else
        cout << "Right now the animals are on full rations." << endl;
    cout << "1 - Full rations (" << ark.getMonthlyFoodNeed(false) << " food per month)" << endl;
    cout << "2 - Half rations (" << ark.getMonthlyFoodNeed(true)
         << " food per month, but more sickness and hungrier predators)" << endl;
    cout << "0 - Back" << endl;
    cout << "Choice: ";

    int choice = readNumber(0, 2);
    if (choice == 1)
    {
        ark.setHalfRations(false);
        cout << "Everyone gets full rations." << endl;
    }
    else if (choice == 2)
    {
        ark.setHalfRations(true);
        cout << "Everyone is on half rations now." << endl;
    }
}

void vetMenu(Ark& ark)
{
    // keeps going until nobody is sick, the medicine runs out, or the player picks 0
    while (true)
    {
        cout << endl << "VET CARE (medicine left: " << ark.getMedicine() << ")" << endl;
        if (ark.countSick() == 0)
        {
            cout << "Nobody is sick right now." << endl;
            return;
        }

        ark.showSickAnimals();
        if (ark.getMedicine() == 0)
        {
            cout << "You're out of medicine. Maybe a supply crate will float by." << endl;
            return;
        }

        cout << "Enter the animal # to treat (0 to go back): ";
        int number = readNumber(0, ark.getPopulation());
        if (number <= 0)
            return;
        ark.treatAnimal(number);
    }
}

void guardMenu(Ark& ark)
{
    cout << endl << "GUARD PREDATORS (food: " << ark.getFood() << ")" << endl;

    cout << "1 - Goldfish divider: keeps the piranhas away from the goldfish. ";
    if (ark.hasDivider())
        cout << "[BUILT]" << endl;
    else
        cout << "Costs " << ark.getDividerCost() << " food." << endl;

    cout << "2 - Chicken coop: keeps the hawks away from the chickens. ";
    if (ark.hasCoop())
        cout << "[BUILT]" << endl;
    else
        cout << "Costs " << ark.getCoopCost() << " food." << endl;

    cout << "0 - Back" << endl;
    cout << "Choice: ";

    int choice = readNumber(0, 2);
    if (choice == 1)
        ark.buildDivider();
    else if (choice == 2)
        ark.buildCoop();
}

void releaseMenu(Ark& ark)
{
    cout << endl << "RELEASE AN ANIMAL" << endl;
    cout << "Releasing animals saves food and space. Hawks fly away and fish" << endl;
    cout << "swim off. Mammals and chickens (they can't fly far) have to stay." << endl;

    if (ark.countReleasable() == 0)
    {
        cout << "There's nobody you can release right now." << endl;
        return;
    }

    ark.showReleasableAnimals();
    cout << "Enter the animal # to release (0 to go back): ";
    int number = readNumber(0, ark.getPopulation());
    if (number <= 0)
        return;

    const Animal* animal = ark.getAnimal(number);
    if (animal == nullptr)
        return;

    // mammals and chickens just print why they can't go
    if (!animal->canBeReleased())
    {
        ark.releaseAnimal(number);
        return;
    }

    // releasing the last male or female of a species ends the game, so double check
    if (ark.isLastOfGender(number))
    {
        cout << "WARNING: That's your last " << animal->getGenderWord() << " "
             << getSpeciesName(animal->getSpecies()) << ". Releasing it ends the game!" << endl;
        if (!askYesNo("Release it anyway?"))
        {
            cout << "Okay, it stays on the ark." << endl;
            return;
        }
    }

    ark.releaseAnimal(number);
}

void showGameOver(const Ark& ark)
{
    cout << endl;
    if (ark.hasWon())
    {
        cout << "**********************************************************" << endl;
        cout << "  The rain stopped and the ark landed on a mountain!" << endl;
        cout << "  You made it " << WIN_MONTH << " months with every species alive. YOU WIN!" << endl;
        cout << "**********************************************************" << endl;
    }
    else
    {
        cout << "**********************************************************" << endl;
        cout << "  GAME OVER after " << ark.getMonth() << " months." << endl;
        cout << "  " << ark.getLoseReason() << endl;
        cout << "**********************************************************" << endl;
    }
    ark.showStats();
}
