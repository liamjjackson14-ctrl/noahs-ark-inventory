// ark.h
// the ark class holds every animal and runs the game: passing months,
// feeding, sickness, predators, babies, random events, and saving and
// loading the game.

#ifndef ARK_H
#define ARK_H

#include <string>
#include <vector>
#include "Animal.h"

const int MAX_ANIMALS = 50;   // the ark can't hold more than this
const int WIN_MONTH = 36;     // make it this far with every species to win

// difficulty levels
const int EASY = 1;
const int NORMAL = 2;
const int HARD = 3;

class Ark
{
public:
    Ark();
    ~Ark();

    // starting, saving and loading a game
    void newGame(int level);
    bool saveGame(std::string filename) const;
    bool loadGame(std::string filename);

    // menu option 1: let a month pass (this prints the monthly report)
    void passMonth();

    // things the menus print
    void showStatus() const;
    void showInventory() const;
    void showSickAnimals() const;
    void showReleasableAnimals() const;
    void showStats() const;

    // the player's moves. "number" is the animal's number in the inventory.
    void setHalfRations(bool half);
    bool treatAnimal(int number);
    bool buildDivider();
    bool buildCoop();
    bool releaseAnimal(int number);

    // getters
    int getMonth() const;
    int getFood() const;
    int getMedicine() const;
    int getPopulation() const;
    std::string getDifficultyName() const;
    bool isHalfRations() const;
    bool hasDivider() const;
    bool hasCoop() const;
    int getDividerCost() const;
    int getCoopCost() const;
    int getMonthlyFoodNeed(bool half) const;
    int countSick() const;
    int countReleasable() const;
    int countSpecies(int species) const;
    int countGender(int species, char gender) const;
    int getOldestAge(int species) const;
    bool isLastOfGender(int number) const;
    const Animal* getAnimal(int number) const;

    // checking if the game is over
    bool isOver() const;
    bool hasWon() const;
    std::string getLoseReason() const;

private:
    std::vector<Animal*> animals;   // everyone on board
    int month;
    int difficulty;
    int food;
    int medicine;
    bool halfRations;
    bool dividerBuilt;    // keeps the piranhas away from the goldfish
    bool coopBuilt;       // keeps the hawks away from the chickens
    bool won;
    bool lost;
    std::string loseReason;

    // stats shown at the end of the voyage
    int births;
    int deathsOldAge;
    int deathsSickness;
    int deathsStarved;
    int deathsEaten;
    int released;
    int peakPopulation;

    // numbers that change with the difficulty
    int startFood;
    int startMedicine;
    int catchMin;          // least food the family catches in a month
    int catchMax;          // most food the family catches in a month
    int sickChance;        // % chance a healthy animal gets sick each month
    int crowdBonus;        // extra % when the ark is crowded
    int hungerBonus;       // extra % on half rations
    int sickDeathChance;   // % chance a sick animal dies each month
    int recoverChance;     // % chance a sick animal gets better by itself
    int piranhaChance;     // % chance a piranha eats a goldfish each month
    int hawkChance;        // % chance a hawk eats a chicken each month
    int eventChance;       // % chance of a random event each month
    int dividerCost;
    int coopCost;

    // helpers
    void setDifficulty(int level);
    void resetGame();
    void clearAnimals();
    void removeAnimal(int index);
    std::string makeName() const;
    bool nameInUse(std::string name) const;
    std::string label(const Animal* animal) const;
    void showWarnings() const;

    // the steps of a month, in the order they happen
    void checkOldAge();
    void haveBabies();
    void checkSickAnimals();
    void goFishing();
    void feedAnimals();
    void predatorsHunt();
    void hunt(int predator, int prey, int percent, int adultAge);
    void spreadSickness();
    void randomEvent();
    void checkForLoss();
};

// random number helpers
int randomNumber(int low, int high);   // a number from low to high
bool chance(int percent);             // true "percent" times out of 100

#endif
