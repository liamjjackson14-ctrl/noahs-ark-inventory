// animal.h
// this file has the animal class and the three kinds of animals that
// inherit from it: mammal, bird and fish. every animal on the ark is one
// of these three kinds.

#ifndef ANIMAL_H
#define ANIMAL_H

#include <string>

// each species gets a number. numbers are easy to save to a file.
const int OTTER = 0;
const int RACCOON = 1;
const int GOLDFISH = 2;
const int PIRANHA = 3;
const int CHICKEN = 4;
const int HAWK = 5;
const int NUM_SPECIES = 6;

// returns the name of a species, like "otter"
std::string getSpeciesName(int species);

// returns the plural name of a species, like "otters"
std::string getSpeciesPlural(int species);

// the base class for every animal on the ark
class Animal
{
public:
    Animal(int newSpecies, char newGender, int newAge, std::string newName);
    virtual ~Animal();

    // getters
    int getSpecies() const;
    char getGender() const;             // 'M' or 'F'
    std::string getGenderWord() const;  // "male" or "female"
    int getAge() const;                 // in months
    std::string getName() const;
    bool isSick() const;

    // setter
    void setSick(bool isNowSick);

    // adds one month to the animal's age
    void ageOneMonth();

    // how much food the animal eats in a month on full rations
    int getFoodNeed() const;

    // the animal dies of old age when it gets this old (in months)
    int getLifespan() const;

    // true if this is a female who has a baby this month
    bool isInHeat() const;

    // returns a line like "I am Nugget, a female otter, 14 months old"
    std::string describe() const;

    // mammals, birds and fish each answer these differently
    virtual std::string getType() const = 0;            // "mammal", "bird" or "fish"
    virtual int getBirthCycle() const = 0;               // months between babies
    virtual bool canBeReleased() const = 0;              // can it leave the ark?
    virtual std::string getReleaseMessage() const = 0;   // what happens when you try

private:
    int species;
    char gender;
    int age;
    std::string name;
    bool sick;
};

// mammals have a baby every 12 months and have to stay on the ark
class Mammal : public Animal
{
public:
    Mammal(int newSpecies, char newGender, int newAge, std::string newName);
    virtual std::string getType() const;
    virtual int getBirthCycle() const;
    virtual bool canBeReleased() const;
    virtual std::string getReleaseMessage() const;
};

// birds have a baby every 9 months and can fly away (but chickens can't fly far)
class Bird : public Animal
{
public:
    Bird(int newSpecies, char newGender, int newAge, std::string newName);
    virtual std::string getType() const;
    virtual int getBirthCycle() const;
    virtual bool canBeReleased() const;
    virtual std::string getReleaseMessage() const;
};

// fish have a baby every 6 months and can swim away
class Fish : public Animal
{
public:
    Fish(int newSpecies, char newGender, int newAge, std::string newName);
    virtual std::string getType() const;
    virtual int getBirthCycle() const;
    virtual bool canBeReleased() const;
    virtual std::string getReleaseMessage() const;
};

// makes a new mammal, bird or fish depending on the species.
// whoever calls this has to delete the animal later.
Animal* createAnimal(int newSpecies, char newGender, int newAge, std::string newName);

#endif
