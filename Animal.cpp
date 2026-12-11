// animal.cpp
// code for the animal class and the mammal, bird and fish classes.

#include "Animal.h"
using namespace std;

// returns the name of a species
string getSpeciesName(int species)
{
    if (species == OTTER)
        return "otter";
    if (species == RACCOON)
        return "raccoon";
    if (species == GOLDFISH)
        return "goldfish";
    if (species == PIRANHA)
        return "piranha";
    if (species == CHICKEN)
        return "chicken";
    if (species == HAWK)
        return "hawk";
    return "mystery animal";
}

// returns the plural name of a species
string getSpeciesPlural(int species)
{
    if (species == OTTER)
        return "otters";
    if (species == RACCOON)
        return "raccoons";
    if (species == GOLDFISH)
        return "goldfish";
    if (species == PIRANHA)
        return "piranhas";
    if (species == CHICKEN)
        return "chickens";
    if (species == HAWK)
        return "hawks";
    return "mystery animals";
}

// ---------------- animal ----------------

Animal::Animal(int newSpecies, char newGender, int newAge, string newName)
{
    species = newSpecies;
    gender = newGender;
    age = newAge;
    name = newName;
    sick = false;
}

// nothing to clean up, but the destructor has to be virtual because the
// ark deletes animals through animal pointers
Animal::~Animal()
{
}

int Animal::getSpecies() const
{
    return species;
}

char Animal::getGender() const
{
    return gender;
}

string Animal::getGenderWord() const
{
    if (gender == 'M')
        return "male";
    return "female";
}

int Animal::getAge() const
{
    return age;
}

string Animal::getName() const
{
    return name;
}

bool Animal::isSick() const
{
    return sick;
}

void Animal::setSick(bool isNowSick)
{
    sick = isNowSick;
}

void Animal::ageOneMonth()
{
    age++;
}

// bigger animals eat more food each month
int Animal::getFoodNeed() const
{
    if (species == OTTER)
        return 3;
    if (species == RACCOON)
        return 2;
    if (species == GOLDFISH)
        return 1;
    if (species == PIRANHA)
        return 3;
    if (species == CHICKEN)
        return 1;
    if (species == HAWK)
        return 2;
    return 1;
}

// how many months each species lives (shortened so it matters in a 36 month game)
int Animal::getLifespan() const
{
    if (species == OTTER)
        return 44;
    if (species == RACCOON)
        return 40;
    if (species == GOLDFISH)
        return 30;
    if (species == PIRANHA)
        return 48;
    if (species == CHICKEN)
        return 34;
    if (species == HAWK)
        return 48;
    return 36;
}

// a female has a baby every time her age hits her birth cycle
// for fish that's at 6, 12, 18... months old
bool Animal::isInHeat() const
{
    if (gender != 'F' || age == 0)
        return false;
    return age % getBirthCycle() == 0;
}

string Animal::describe() const
{
    string text = "I am " + name + ", a " + getGenderWord() + " " + getSpeciesName(species) + ", ";
    text += to_string(age);
    if (age == 1)
        text += " month old";
    else
        text += " months old";
    if (sick)
        text += " (sick)";
    return text;
}

// ---------------- mammal ----------------

Mammal::Mammal(int newSpecies, char newGender, int newAge, string newName)
    : Animal(newSpecies, newGender, newAge, newName)
{
}

string Mammal::getType() const
{
    return "mammal";
}

int Mammal::getBirthCycle() const
{
    return 12;
}

bool Mammal::canBeReleased() const
{
    return false;
}

string Mammal::getReleaseMessage() const
{
    return "has to stay on the ark. There's no land for mammals yet!";
}

// ---------------- burd ----------------

Bird::Bird(int newSpecies, char newGender, int newAge, string newName)
    : Animal(newSpecies, newGender, newAge, newName)
{
}

string Bird::getType() const
{
    return "bird";
}

int Bird::getBirthCycle() const
{
    return 9;
}

// chickens can't fly far, so they can't leave
bool Bird::canBeReleased() const
{
    return getSpecies() != CHICKEN;
}

string Bird::getReleaseMessage() const
{
    if (getSpecies() == CHICKEN)
        return "can't fly far! Chickens can only manage short flights, so it waddles back inside.";
    return "spreads its wings and flies off over the floodwater.";
}

// ---------------- fih ----------------

Fish::Fish(int newSpecies, char newGender, int newAge, string newName)
    : Animal(newSpecies, newGender, newAge, newName)
{
}

string Fish::getType() const
{
    return "fish";
}

int Fish::getBirthCycle() const
{
    return 6;
}

bool Fish::canBeReleased() const
{
    return true;
}

string Fish::getReleaseMessage() const
{
    return "swims off into the floodwater.";
}

// ---------------- making animals ----------------

// picks the right class for the species
Animal* createAnimal(int species, char gender, int age, string name)
{
    if (species == OTTER || species == RACCOON)
        return new Mammal(species, gender, age, name);
    if (species == CHICKEN || species == HAWK)
        return new Bird(species, gender, age, name);
    return new Fish(species, gender, age, name);
}
