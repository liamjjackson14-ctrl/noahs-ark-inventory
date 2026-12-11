// ark.cpp
// all of the game rules are in here like aging, feeding, sickness, predators,
// babies, random events, and saving/loading the game

#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstdlib>
#include "Ark.h"
using namespace std;

// predators start hunting once they are this many months old
const int PIRANHA_ADULT_AGE = 6;
const int HAWK_ADULT_AGE = 9;

// the ark counts as crowded when it has more animals than this
const int CROWDED = 35;

// % chance that an animal who didn't get fed starves to death
const int STARVE_CHANCE = 50;

// % chance that a storm breaks the divider or the coop
const int STORM_BREAK_CHANCE = 25;

// the first line of every save file 
const string SAVE_HEADER = "NOAHS_ARK_SAVE";

// funny names for the animals
const string FUNNY_NAMES[] = { "Bart Simpson", "Shrek", "Gandalf",
    "Frodo", "Gollum", "Darth Vader", "Yoda", "Chewbacca",
    "Jar Jar Binks", "Dobby", "Hagrid", "Voldemort", "Sherlock Holmes",
    "Captain Ahab", "Moby Dick", "Gatsby", "Walter White", "Saul Goodman",
    "SpongeBob", "Patrick Star", "Squidward",
    "Plankton", "Mr. Krabs", "Peter Griffin", "Michael Scott", "Dwight Schrute",
    "Ron Swanson", "Rick Sanchez", "Mario", "Luigi", "Wario",
    "Kirby", "Pikachu", "Snorlax", "Godzilla", "King Kong",
    "Nemo", "Dory", "Jack Sparrow", "Forrest Gump", "Rocky Balboa",
    "Pumbaa", "Scooby-Doo", "Garfield", "The Grinch", "Batman",
    "The Joker", "Paddington", "Winnie the Pooh", "Kermit", "Miss Piggy",
    "Dracula", "Frankenstein", "Captain Hook", "Master Chief", "Elmo","Nicolas Cage", "Keanu Reeves", "The Rock",
    "Gordon Ramsay", "Snoop Dogg", "Shaquille O'Neal", "Guy Fieri", "Bob Ross",
    "Steve Irwin", "Danny Trejo", "Morgan Freeman", "Betty White", "Dolly Parton",
    "Pedro Pascal", "Jeff Goldblum", "Martha Stewart", "Tom Hanks", "Bill Nye",
    "Neil deGrasse Tyson", "Mr. T", "Bill Murray", "Michael Jordan", "Oprah",
    "Cher", "Ozzy Osbourne", "Mike Tyson", "Tony Hawk", "Flavor Flav",
    "Chuck Norris", "Jeff Bezos", "Mark Zuckerberg", "Abraham Lincoln", "Napoleon",
    "Julius Caesar", "Cleopatra", "Genghis Khan", "Albert Einstein", "Shakespeare", "Bobby Fischer", "Mittens",
    "Hikaru Nakamura", "Magnus Carlsen", "Levy Rozman", "Adam Sandler", "Donald Trump",
    "Bernie Sanders", "Jennifer Aniston", "Mud", "Lightning McQueen", "Snoozy",
    "Beef Wellington", "Cheddar", "Nacho", "Chimichanga", "Gerald",
    "Dinky", "Elon Musk", "Farty", "Clumpy", "Masayoshi Takanaka", "Concrete", "Denim", "Drywall", "Gravel", "Plywood",
    "Linoleum", "Tupperware", "Bubble Wrap", "Duct Tape", "Corduroy",
    "Polyester", "Spandex", "Styrofoam", "Asphalt", "Rebar",
    "Grout", "Cinder Block", "Traffic Cone", "Lint", "Dryer Sheet",
    "Flip Flop", "Crocs", "Fanny Pack", "Lawn Chair", "Toaster",
    "Spork", "Ladle", "Doorknob", "Mailbox", "Shopping Cart",
    "Speed Bump", "Pothole", "Wet Floor Sign", "Ceiling Fan", "Fax Machine",
    "Tax Form", "Jury Duty", "Wednesday", "Moist", "Damp",
    "Gutter", "Tarp", "Sandpaper", "Paperclip", "Stapler",
    "Printer Jam", "Cardboard", "Garden Hose", "Lukewarm", "Soggy Bread", "LeBron", "Chief Keef", "Gucci Mane", "Waka Flocka Flame",
    "Megatron"
};
const int NUM_NAMES = (int)(sizeof(FUNNY_NAMES) / sizeof(FUNNY_NAMES[0]));

// ---------------- random number helpers ----------------

// returns a random whole number from low to high
int randomNumber(int low, int high)
{
    if (high <= low)
        return low;
    return low + rand() % (high - low + 1);
}

// returns true "percent" times out of 100
bool chance(int percent)
{
    return rand() % 100 < percent;
}

// ---------------- setting up ----------------

Ark::Ark()
{
    setDifficulty(NORMAL);
    resetGame();
}

// delete every animal so we don't leak memory
Ark::~Ark()
{
    clearAnimals();
}

// sets all the numbers that depend on the difficulty
void Ark::setDifficulty(int level)
{
    if (level == EASY)
    {
        difficulty = EASY;
        startFood = 450;
        startMedicine = 10;
        catchMin = 40;
        catchMax = 60;
        sickChance = 1;
        crowdBonus = 1;
        hungerBonus = 2;
        sickDeathChance = 15;
        recoverChance = 40;
        piranhaChance = 10;
        hawkChance = 10;
        eventChance = 25;
        dividerCost = 40;
        coopCost = 40;
    }
    else if (level == HARD)
    {
        difficulty = HARD;
        startFood = 320;
        startMedicine = 6;
        catchMin = 24;
        catchMax = 42;
        sickChance = 2;
        crowdBonus = 2;
        hungerBonus = 3;
        sickDeathChance = 25;
        recoverChance = 30;
        piranhaChance = 30;
        hawkChance = 30;
        eventChance = 30;
        dividerCost = 60;
        coopCost = 60;
    }
    else
    {
        difficulty = NORMAL;
        startFood = 380;
        startMedicine = 8;
        catchMin = 32;
        catchMax = 52;
        sickChance = 2;
        crowdBonus = 1;
        hungerBonus = 2;
        sickDeathChance = 18;
        recoverChance = 35;
        piranhaChance = 20;
        hawkChance = 20;
        eventChance = 25;
        dividerCost = 50;
        coopCost = 50;
    }
}

// puts every counter back to the start of a game (and empties the ark)
void Ark::resetGame()
{
    clearAnimals();
    month = 0;
    food = startFood;
    medicine = startMedicine;
    halfRations = false;
    dividerBuilt = false;
    coopBuilt = false;
    won = false;
    lost = false;
    loseReason = "";
    births = 0;
    deathsOldAge = 0;
    deathsSickness = 0;
    deathsStarved = 0;
    deathsEaten = 0;
    released = 0;
    peakPopulation = 0;
}

// starts a new game with one male and one female of every species
void Ark::newGame(int level)
{
    setDifficulty(level);
    resetGame();

    for (int s = 0; s < NUM_SPECIES; s++)
    {
        animals.push_back(createAnimal(s, 'M', 0, makeName()));
        animals.push_back(createAnimal(s, 'F', 0, makeName()));
    }
    peakPopulation = getPopulation();

    // on easy mode the family already built the divider and the coop
    if (difficulty == EASY)
    {
        dividerBuilt = true;
        coopBuilt = true;
    }
}

// deletes every animal and empties the list
void Ark::clearAnimals()
{
    for (int i = 0; i < getPopulation(); i++)
        delete animals[i];
    animals.clear();
}

// deletes one animal and takes it out of the list
void Ark::removeAnimal(int index)
{
    delete animals[index];
    animals.erase(animals.begin() + index);
}

// picks a funny name nobody on the ark is using yet
string Ark::makeName() const
{
    string name = FUNNY_NAMES[rand() % NUM_NAMES];

    // try a few more times if the name is taken
    int tries = 0;
    while (nameInUse(name) && tries < 30)
    {
        name = FUNNY_NAMES[rand() % NUM_NAMES];
        tries++;
    }

    // still taken? then this one is a junior
    while (nameInUse(name))
        name = name + " Jr.";

    return name;
}

bool Ark::nameInUse(string name) const
{
    for (int i = 0; i < getPopulation(); i++)
    {
        if (animals[i]->getName() == name)
            return true;
    }
    return false;
}

// returns something like "Conceerterererererwerw the otter"
string Ark::label(const Animal* animal) const
{
    return animal->getName() + " the " + getSpeciesName(animal->getSpecies());
}

// ---------------- passing a month ----------------

void Ark::passMonth()
{
    if (isOver())
        return;

    month++;
    cout << endl << "=============== MONTH " << month << " REPORT ===============" << endl;

    // everybody gets a month older
    for (int i = 0; i < getPopulation(); i++)
        animals[i]->ageOneMonth();

    checkOldAge();
    haveBabies();
    checkSickAnimals();
    goFishing();
    feedAnimals();
    predatorsHunt();
    spreadSickness();
    randomEvent();

    if (getPopulation() > peakPopulation)
        peakPopulation = getPopulation();

    checkForLoss();
    if (!lost && month >= WIN_MONTH)
        won = true;

    cout << "Animals on board: " << getPopulation() << "/" << MAX_ANIMALS
         << "   Food left: " << food << "   Medicine: " << medicine << endl;
}

// animals that reach their lifespan die of old age
void Ark::checkOldAge()
{
    // go backwards so removing an animal doesn't skip the next one
    for (int i = getPopulation() - 1; i >= 0; i--)
    {
        if (animals[i]->getAge() >= animals[i]->getLifespan())
        {
            cout << label(animals[i]) << " died of old age at " << animals[i]->getAge() << " months." << endl;
            deathsOldAge++;
            removeAnimal(i);
        }
    }
}

// animals that were already sick either die, get better, or stay sick.
// (animals that get sick this month don't check until next month, so the
// player always gets a turn to give them medicine.)
void Ark::checkSickAnimals()
{
    for (int i = getPopulation() - 1; i >= 0; i--)
    {
        if (animals[i]->isSick())
        {
            if (chance(sickDeathChance))
            {
                cout << label(animals[i]) << " died from being sick." << endl;
                deathsSickness++;
                removeAnimal(i);
            }
            else if (chance(recoverChance))
            {
                animals[i]->setSick(false);
                cout << label(animals[i]) << " got better on its own." << endl;
            }
            else
            {
                cout << label(animals[i]) << " is still sick." << endl;
            }
        }
    }
}

// noah's family catches some food from the floodwater
void Ark::goFishing()
{
    int caught = randomNumber(catchMin, catchMax);
    food = food + caught;
    cout << "Noah's family caught " << caught << " food from the floodwater." << endl;
}

// every animal eats. if the food runs out, the rest go hungry.
void Ark::feedAnimals()
{
    int eaten = 0;
    vector<int> hungry;   // spots of the animals that didn't get fed

    for (int i = 0; i < getPopulation(); i++)
    {
        int need = animals[i]->getFoodNeed();
        if (halfRations)
            need = (need + 1) / 2;

        if (food >= need)
        {
            food = food - need;
            eaten = eaten + need;
        }
        else
        {
            hungry.push_back(i);
        }
    }

    cout << "The animals ate " << eaten << " food";
    if (halfRations)
        cout << " (half rations)";
    cout << "." << endl;

    if (hungry.size() == 0)
        return;

    cout << "There wasn't enough food! " << hungry.size() << " animal(s) went hungry." << endl;

    // go backwards so removing an animal doesn't mess up the other spots
    for (int h = (int)hungry.size() - 1; h >= 0; h--)
    {
        int i = hungry[h];
        if (chance(STARVE_CHANCE))
        {
            cout << label(animals[i]) << " starved." << endl;
            deathsStarved++;
            removeAnimal(i);
        }
        else if (!animals[i]->isSick())
        {
            animals[i]->setSick(true);
            cout << label(animals[i]) << " is weak from hunger and got sick." << endl;
        }
    }
}

// predators eat their prey unless the player built a divider or coop
void Ark::predatorsHunt()
{
    if (!dividerBuilt)
        hunt(PIRANHA, GOLDFISH, piranhaChance, PIRANHA_ADULT_AGE);
    if (!coopBuilt)
        hunt(HAWK, CHICKEN, hawkChance, HAWK_ADULT_AGE);
}

void Ark::hunt(int predator, int prey, int percent, int adultAge)
{
    // hungry predators hunt twice as often
    if (halfRations)
        percent = percent * 2;

    // first find out which grown-up predators catch something this month
    vector<string> hunters;
    for (int i = 0; i < getPopulation(); i++)
    {
        if (animals[i]->getSpecies() == predator && animals[i]->getAge() >= adultAge && chance(percent))
            hunters.push_back(label(animals[i]));
    }

    // then each of them eats a random prey animal
    for (int h = 0; h < (int)hunters.size(); h++)
    {
        int preyCount = countSpecies(prey);
        if (preyCount == 0)
            return;

        int pick = randomNumber(1, preyCount);
        for (int i = 0; i < getPopulation(); i++)
        {
            if (animals[i]->getSpecies() == prey)
            {
                pick--;
                if (pick == 0)
                {
                    cout << hunters[h] << " ate " << label(animals[i]) << "!" << endl;
                    deathsEaten++;
                    removeAnimal(i);
                    break;
                }
            }
        }
    }
}

// healthy animals can catch something, especially when the ark is
// crowded or everyone is on half rations
void Ark::spreadSickness()
{
    int percent = sickChance;
    if (getPopulation() > CROWDED)
        percent = percent + crowdBonus;
    if (halfRations)
        percent = percent + hungerBonus;

    for (int i = 0; i < getPopulation(); i++)
    {
        if (!animals[i]->isSick() && chance(percent))
        {
            animals[i]->setSick(true);
            cout << label(animals[i]) << " got sick." << endl;
        }
    }
}

// females in heat have a baby if they're healthy, there's a male of their
// species on board, and the ark has room
void Ark::haveBabies()
{
    // only check the animals that were here before this month's babies
    int count = getPopulation();
    int noRoom = 0;   // moms who couldn't have a baby because the ark was full

    for (int i = 0; i < count; i++)
    {
        Animal* mom = animals[i];
        if (!mom->isInHeat())
            continue;

        if (mom->isSick())
        {
            cout << label(mom) << " is too sick to have a baby this time." << endl;
            continue;
        }

        if (countGender(mom->getSpecies(), 'M') == 0)
        {
            cout << label(mom) << " can't have a baby because there are no male "
                 << getSpeciesPlural(mom->getSpecies()) << " left." << endl;
            continue;
        }

        if (getPopulation() >= MAX_ANIMALS)
        {
            noRoom++;
            continue;
        }

        // babies are more likely to be whatever gender the species is short on,
        // so one unlucky litter doesn't end the game
        int males = countGender(mom->getSpecies(), 'M');
        int females = countGender(mom->getSpecies(), 'F');
        int boyChance = 50;
        if (males < females)
            boyChance = 70;
        else if (males > females)
            boyChance = 30;

        char gender = 'F';
        if (chance(boyChance))
            gender = 'M';

        string babyName = makeName();
        animals.push_back(createAnimal(mom->getSpecies(), gender, 0, babyName));
        births++;

        if (gender == 'M')
            cout << label(mom) << " had a baby boy named " << babyName << "!" << endl;
        else
            cout << label(mom) << " had a baby girl named " << babyName << "!" << endl;
    }

    if (noRoom > 0)
        cout << "The ark is full, so " << noRoom << " mom(s) couldn't have their babies this month." << endl;
}

// about one month in four, something unexpected happens
void Ark::randomEvent()
{
    if (!chance(eventChance) || getPopulation() == 0)
        return;

    int pick = randomNumber(1, 5);

    if (pick == 1)
    {
        cout << "EVENT: A huge storm rocks the ark!" << endl;
        int victims = randomNumber(1, 3);
        for (int v = 0; v < victims; v++)
        {
            int i = randomNumber(0, getPopulation() - 1);
            if (!animals[i]->isSick())
            {
                animals[i]->setSick(true);
                cout << label(animals[i]) << " got seasick and is now sick." << endl;
            }
        }
        if (dividerBuilt && chance(STORM_BREAK_CHANCE))
        {
            dividerBuilt = false;
            cout << "The storm smashed the goldfish divider! The piranhas can get to them again." << endl;
        }
        if (coopBuilt && chance(STORM_BREAK_CHANCE))
        {
            coopBuilt = false;
            cout << "The storm wrecked the chicken coop! The hawks can get to them again." << endl;
        }
    }
    else if (pick == 2)
    {
        int ruined = food / 5;
        food = food - ruined;
        cout << "EVENT: The ark sprang a leak! " << ruined << " food got soaked and ruined." << endl;
    }
    else if (pick == 3)
    {
        int extra = randomNumber(30, 60);
        food = food + extra;
        cout << "EVENT: Calm seas! The family caught " << extra << " extra food." << endl;
    }
    else if (pick == 4)
    {
        int found = randomNumber(1, 2);
        medicine = medicine + found;
        cout << "EVENT: A crate floated by with " << found << " medicine inside!" << endl;
    }
    else
    {
        cout << "EVENT: A rainbow! Everyone on the ark is in a good mood." << endl;
        // a random sick animal (if there is one) feels better
        int sickCount = countSick();
        if (sickCount > 0)
        {
            int pickSick = randomNumber(1, sickCount);
            for (int i = 0; i < getPopulation(); i++)
            {
                if (animals[i]->isSick())
                {
                    pickSick--;
                    if (pickSick == 0)
                    {
                        animals[i]->setSick(false);
                        cout << label(animals[i]) << " felt so good it got better!" << endl;
                        break;
                    }
                }
            }
        }
    }
}

// the game is lost if a species is gone or can't have babies anymore
void Ark::checkForLoss()
{
    for (int s = 0; s < NUM_SPECIES; s++)
    {
        if (countSpecies(s) == 0)
        {
            lost = true;
            loseReason = "The " + getSpeciesPlural(s) + " went extinct.";
            return;
        }
        if (countGender(s, 'M') == 0)
        {
            lost = true;
            loseReason = "There are no male " + getSpeciesPlural(s) + " left, so they can't have babies.";
            return;
        }
        if (countGender(s, 'F') == 0)
        {
            lost = true;
            loseReason = "There are no female " + getSpeciesPlural(s) + " left, so they can't have babies.";
            return;
        }
    }
}

// ---------------- the player's moves ----------------

void Ark::setHalfRations(bool half)
{
    halfRations = half;
}

// vet care: one medicine cures one sick animal
bool Ark::treatAnimal(int number)
{
    if (number < 1 || number > getPopulation())
    {
        cout << "There's no animal #" << number << "." << endl;
        return false;
    }

    Animal* animal = animals[number - 1];
    if (!animal->isSick())
    {
        cout << label(animal) << " isn't sick." << endl;
        return false;
    }
    if (medicine <= 0)
    {
        cout << "You're out of medicine." << endl;
        return false;
    }

    medicine--;
    animal->setSick(false);
    cout << "You gave " << label(animal) << " some medicine. All better!" << endl;
    return true;
}

// guard predators: the divider keeps piranhas away from goldfish
bool Ark::buildDivider()
{
    if (dividerBuilt)
    {
        cout << "The goldfish divider is already built." << endl;
        return false;
    }
    if (food < dividerCost)
    {
        cout << "You need " << dividerCost << " food to build the divider, but you only have " << food << "." << endl;
        return false;
    }

    food = food - dividerCost;
    dividerBuilt = true;
    cout << "Noah's family built a divider in the fish tank. The piranhas can't reach the goldfish now!" << endl;
    return true;
}

// guard predators: the coop keeps hawks away from chickens
bool Ark::buildCoop()
{
    if (coopBuilt)
    {
        cout << "The chicken coop is already built." << endl;
        return false;
    }
    if (food < coopCost)
    {
        cout << "You need " << coopCost << " food to build the coop, but you only have " << food << "." << endl;
        return false;
    }

    food = food - coopCost;
    coopBuilt = true;
    cout << "Noah's family built a coop around the chickens. The hawks can't reach them now!" << endl;
    return true;
}

// lets a bird fly off or a fish swim away to save food and space
bool Ark::releaseAnimal(int number)
{
    if (number < 1 || number > getPopulation())
    {
        cout << "There's no animal #" << number << "." << endl;
        return false;
    }

    Animal* animal = animals[number - 1];
    cout << label(animal) << " " << animal->getReleaseMessage() << endl;
    if (!animal->canBeReleased())
        return false;

    released++;
    removeAnimal(number - 1);
    checkForLoss();
    return true;
}

// ---------------- showing information ----------------

// the block at the top of the menu, with warnings when something needs attention
void Ark::showStatus() const
{
    int need = getMonthlyFoodNeed(halfRations);

    cout << endl << "--------------------------------------------------------" << endl;
    cout << "Food: " << food;
    if (need > 0)
        cout << " (about " << food / need << " months' worth)";
    cout << "   Medicine: " << medicine << "   Rations: ";
    if (halfRations)
        cout << "half" << endl;
    else
        cout << "full" << endl;
    cout << "Animals: " << getPopulation() << "/" << MAX_ANIMALS
         << "   Difficulty: " << getDifficultyName() << endl;
    showWarnings();
    cout << "--------------------------------------------------------" << endl;
}

void Ark::showWarnings() const
{
    int sickCount = countSick();
    if (sickCount > 0)
    {
        if (medicine > 0)
            cout << "WARNING: " << sickCount << " sick animal(s). Use vet care (option 5) before they get worse." << endl;
        else
            cout << "WARNING: " << sickCount << " sick animal(s) and no medicine left!" << endl;
    }

    if (!dividerBuilt && getOldestAge(PIRANHA) >= PIRANHA_ADULT_AGE - 2)
        cout << "WARNING: Piranhas eat goldfish once they're " << PIRANHA_ADULT_AGE
             << " months old. Build the divider (option 6)!" << endl;

    if (!coopBuilt && getOldestAge(HAWK) >= HAWK_ADULT_AGE - 2)
        cout << "WARNING: Hawks eat chickens once they're " << HAWK_ADULT_AGE
             << " months old. Build the coop (option 6)!" << endl;

    int need = getMonthlyFoodNeed(halfRations);
    if (need > 0 && food < need * 3)
        cout << "WARNING: Food is running low. Try half rations (option 4) or release some animals (option 7)." << endl;

    if (getPopulation() >= MAX_ANIMALS - 5)
        cout << "WARNING: The ark is almost full. New babies won't fit, so release some animals (option 7)." << endl;

    // list every species that's down to its last male or last female
    string atRisk = "";
    for (int s = 0; s < NUM_SPECIES; s++)
    {
        if (countGender(s, 'M') == 1 || countGender(s, 'F') == 1)
        {
            if (atRisk != "")
                atRisk = atRisk + ", ";
            atRisk = atRisk + getSpeciesPlural(s);
        }
    }
    if (atRisk != "")
        cout << "AT RISK (only 1 male or 1 female left): " << atRisk << endl;
}

void Ark::showInventory() const
{
    cout << endl << "=============== INVENTORY: " << getPopulation() << " animals ===============" << endl;

    // a count for each species first
    for (int s = 0; s < NUM_SPECIES; s++)
    {
        cout << left << setw(12) << getSpeciesName(s) << right << setw(3) << countSpecies(s)
             << "  (" << countGender(s, 'M') << " male, " << countGender(s, 'F') << " female)" << endl;
    }
    cout << endl;

    // then every animal
    for (int i = 0; i < getPopulation(); i++)
        cout << "Animal #" << i + 1 << ": " << animals[i]->describe() << endl;
}

void Ark::showSickAnimals() const
{
    for (int i = 0; i < getPopulation(); i++)
    {
        if (animals[i]->isSick())
            cout << "Animal #" << i + 1 << ": " << animals[i]->describe() << endl;
    }
}

void Ark::showReleasableAnimals() const
{
    for (int i = 0; i < getPopulation(); i++)
    {
        if (animals[i]->canBeReleased())
            cout << "Animal #" << i + 1 << ": " << animals[i]->describe() << endl;
    }
}

// the end-of-voyage stats
void Ark::showStats() const
{
    int deaths = deathsOldAge + deathsSickness + deathsStarved + deathsEaten;

    cout << endl << "=============== VOYAGE STATS ===============" << endl;
    cout << "Months on the ark:      " << month << endl;
    cout << "Difficulty:             " << getDifficultyName() << endl;
    cout << "Babies born:            " << births << endl;
    cout << "Animals that died:      " << deaths << endl;
    cout << "   Old age:   " << deathsOldAge << endl;
    cout << "   Sickness:  " << deathsSickness << endl;
    cout << "   Starved:   " << deathsStarved << endl;
    cout << "   Eaten:     " << deathsEaten << endl;
    cout << "Animals released:       " << released << endl;
    cout << "Most animals at once:   " << peakPopulation << endl;
    cout << "Animals at the end:     " << getPopulation() << endl;
    for (int s = 0; s < NUM_SPECIES; s++)
    {
        cout << "   " << left << setw(12) << getSpeciesName(s) << right << setw(3) << countSpecies(s)
             << "  (" << countGender(s, 'M') << " male, " << countGender(s, 'F') << " female)" << endl;
    }

    if (won)
    {
        cout << "Noah's rating: ";
        if (getPopulation() >= 40)
            cout << "Legendary zookeeper" << endl;
        else if (getPopulation() >= 25)
            cout << "Solid sailor" << endl;
        else
            cout << "Barely made it" << endl;
    }
}

// ---------------- saving and loading ----------------

bool Ark::saveGame(string filename) const
{
    ofstream out(filename);
    if (!out)
    {
        cout << "Couldn't open " << filename << " to save the game." << endl;
        return false;
    }

    out << SAVE_HEADER << endl;
    out << month << " " << difficulty << " " << food << " " << medicine << endl;
    out << halfRations << " " << dividerBuilt << " " << coopBuilt << endl;
    out << births << " " << deathsOldAge << " " << deathsSickness << " " << deathsStarved << " "
        << deathsEaten << " " << released << " " << peakPopulation << endl;
    out << getPopulation() << endl;

    // each animal takes two lines: its numbers, then its name
    for (int i = 0; i < getPopulation(); i++)
    {
        out << animals[i]->getSpecies() << " " << animals[i]->getGender() << " "
            << animals[i]->getAge() << " " << animals[i]->isSick() << endl;
        out << animals[i]->getName() << endl;
    }

    if (!out)
    {
        cout << "Something went wrong while saving the game." << endl;
        return false;
    }
    return true;
}

// loads a saved game. if the file is missing or damaged, the current game
// isn't touched and this returns false.
bool Ark::loadGame(string filename)
{
    ifstream in(filename);
    if (!in)
    {
        cout << "No saved game found (" << filename << ")." << endl;
        return false;
    }

    string header;
    getline(in, header);
    if (header.length() > 0 && header[header.length() - 1] == '\r')
        header.erase(header.length() - 1, 1);
    if (header != SAVE_HEADER)
    {
        cout << filename << " isn't a Noah's Ark save file." << endl;
        return false;
    }

    int newMonth, newDifficulty, newFood, newMedicine;
    int newHalf, newDivider, newCoop;
    int newBirths, newOldAge, newSickness, newStarved, newEaten, newReleased, newPeak;
    int count;
    in >> newMonth >> newDifficulty >> newFood >> newMedicine;
    in >> newHalf >> newDivider >> newCoop;
    in >> newBirths >> newOldAge >> newSickness >> newStarved >> newEaten >> newReleased >> newPeak;
    in >> count;

    if (!in || newMonth < 0 || newMonth >= WIN_MONTH || newDifficulty < EASY || newDifficulty > HARD
        || newFood < 0 || newMedicine < 0 || newHalf < 0 || newHalf > 1 || newDivider < 0 || newDivider > 1
        || newCoop < 0 || newCoop > 1 || newBirths < 0 || newOldAge < 0 || newSickness < 0
        || newStarved < 0 || newEaten < 0 || newReleased < 0 || newPeak < 0
        || count < 0 || count > MAX_ANIMALS)
    {
        cout << "The save file is damaged, so it can't be loaded." << endl;
        return false;
    }

    // read the animals into a separate list first, so a damaged file
    // can't leave the ark half loaded
    vector<Animal*> loaded;
    for (int i = 0; i < count; i++)
    {
        int species, age, sick;
        char gender;
        string name;

        in >> species >> gender >> age >> sick;
        in.ignore(1000, '\n');
        getline(in, name);
        if (name.length() > 0 && name[name.length() - 1] == '\r')
            name.erase(name.length() - 1, 1);

        if (!in || species < 0 || species >= NUM_SPECIES || (gender != 'M' && gender != 'F')
            || age < 0 || age > 200 || sick < 0 || sick > 1 || name.length() == 0)
        {
            for (int j = 0; j < (int)loaded.size(); j++)
                delete loaded[j];
            cout << "The save file is damaged, so it can't be loaded." << endl;
            return false;
        }

        Animal* animal = createAnimal(species, gender, age, name);
        animal->setSick(sick == 1);
        loaded.push_back(animal);
    }

    // everything checked out, so swap in the saved game
    clearAnimals();
    animals = loaded;
    setDifficulty(newDifficulty);
    month = newMonth;
    food = newFood;
    medicine = newMedicine;
    halfRations = (newHalf == 1);
    dividerBuilt = (newDivider == 1);
    coopBuilt = (newCoop == 1);
    births = newBirths;
    deathsOldAge = newOldAge;
    deathsSickness = newSickness;
    deathsStarved = newStarved;
    deathsEaten = newEaten;
    released = newReleased;
    peakPopulation = newPeak;
    won = false;
    lost = false;
    loseReason = "";

    // just in case the file was edited and a species is missing
    checkForLoss();
    return true;
}

// ---------------- getters ----------------

int Ark::getMonth() const
{
    return month;
}

int Ark::getFood() const
{
    return food;
}

int Ark::getMedicine() const
{
    return medicine;
}

int Ark::getPopulation() const
{
    return (int)animals.size();
}

string Ark::getDifficultyName() const
{
    if (difficulty == EASY)
        return "Easy";
    if (difficulty == HARD)
        return "Hard";
    return "Normal";
}

bool Ark::isHalfRations() const
{
    return halfRations;
}

bool Ark::hasDivider() const
{
    return dividerBuilt;
}

bool Ark::hasCoop() const
{
    return coopBuilt;
}

int Ark::getDividerCost() const
{
    return dividerCost;
}

int Ark::getCoopCost() const
{
    return coopCost;
}

// how much food everyone eats in a month
int Ark::getMonthlyFoodNeed(bool half) const
{
    int total = 0;
    for (int i = 0; i < getPopulation(); i++)
    {
        int need = animals[i]->getFoodNeed();
        if (half)
            need = (need + 1) / 2;
        total = total + need;
    }
    return total;
}

int Ark::countSick() const
{
    int count = 0;
    for (int i = 0; i < getPopulation(); i++)
    {
        if (animals[i]->isSick())
            count++;
    }
    return count;
}

int Ark::countReleasable() const
{
    int count = 0;
    for (int i = 0; i < getPopulation(); i++)
    {
        if (animals[i]->canBeReleased())
            count++;
    }
    return count;
}

int Ark::countSpecies(int species) const
{
    int count = 0;
    for (int i = 0; i < getPopulation(); i++)
    {
        if (animals[i]->getSpecies() == species)
            count++;
    }
    return count;
}

int Ark::countGender(int species, char gender) const
{
    int count = 0;
    for (int i = 0; i < getPopulation(); i++)
    {
        if (animals[i]->getSpecies() == species && animals[i]->getGender() == gender)
            count++;
    }
    return count;
}

// age of the oldest animal of a species, or -1 if there are none
int Ark::getOldestAge(int species) const
{
    int oldest = -1;
    for (int i = 0; i < getPopulation(); i++)
    {
        if (animals[i]->getSpecies() == species && animals[i]->getAge() > oldest)
            oldest = animals[i]->getAge();
    }
    return oldest;
}

// true if this animal is the only male (or only female) of its species
bool Ark::isLastOfGender(int number) const
{
    if (number < 1 || number > getPopulation())
        return false;
    const Animal* animal = animals[number - 1];
    return countGender(animal->getSpecies(), animal->getGender()) == 1;
}

// returns the animal with this inventory number, or nullptr if there isn't one
const Animal* Ark::getAnimal(int number) const
{
    if (number < 1 || number > getPopulation())
        return nullptr;
    return animals[number - 1];
}

bool Ark::isOver() const
{
    return won || lost;
}

bool Ark::hasWon() const
{
    return won;
}

string Ark::getLoseReason() const
{
    return loseReason;
}
