# Noah's Ark Inventory Application

A C++ console game for CIS 142 Programming Assignment 10. You're Noah, the flood is here, and you have to keep every species on the ark alive for 36 months.

## Running it in Visual Studio

1. Create a new C++ **Empty Project**.
2. Put `Animal.h`, `Animal.cpp`, `Ark.h`, `Ark.cpp` and `main.cpp` in the project folder.
3. In Solution Explorer, add the `.h` files under Header Files and the `.cpp` files under Source Files (right-click > Add > Existing Item).
4. Press Ctrl+F5 to run.

The game saves to `ark_save.txt` in the project folder.

## The assignment rules (foundation)

- 6 species: 2 mammals, 2 fish and 2 birds.
- The ark starts with one male and one female of each species (12 animals), all 0 months old.
- Each month every animal gets a month older.
- Females give birth every 12 months (mammals), every 6 months (fish) or every 9 months (birds).
- The ark holds at most 50 animals. No babies are born if they won't fit.
- The game is over right away if a species goes extinct or can't reproduce (no males or no females left).
- You win if you reach month 36 with every species still alive.
- Menu: 1 - Let another month pass, 2 - Check inventory, 3 - Quit.
- The inventory lists every animal, like `Animal #1: I am Nugget, a female otter, 14 months old`.
- The game can be saved and loaded.

## Added features

1. **Custom animals.** The species are otters and raccoons (mammals), goldfish and piranhas (fish), and chickens and hawks (birds). They follow the same mammal/fish/bird birth rules as the assignment.
2. **Funny names.** Every animal gets a name like "Shrek" or "Concrete". If a name is already taken, the new animal becomes a "Jr."
3. **Four ways to die:**
   - **Old age.** Goldfish live 30 months and chickens 34. The other species outlive the voyage.
   - **Sickness.** Healthy animals can get sick, more often when the ark is crowded (over 35 animals) or on half rations. A sick animal can't have babies. If it isn't treated, it can die the next month, or it might get better by itself.
   - **Starvation.** Every animal eats each month, and bigger animals eat more. If the food runs out, the animals that didn't get fed can starve or get sick.
   - **Predators.** Piranhas eat goldfish once they're 6 months old. Hawks eat chickens once they're 9 months old.
4. **Feeding (option 4).** Switch between full and half rations. Half rations use about half the food, but animals get sick more often and predators hunt twice as much.
5. **Vet care (option 5).** One medicine cures one sick animal, and you can treat several animals in one visit. Medicine is limited.
6. **Guard predators (option 6).** Build a divider so the piranhas can't reach the goldfish, or a coop so the hawks can't reach the chickens. Each one costs food, and storms can break them.
7. **Release animals (option 7).** Let a hawk fly away or put a fish back in the floodwater to save food and space. Mammals have to stay, and chickens can't fly far, so they stay too. If you try to release the last male or female of a species, the game warns you and asks first.
8. **Monthly report.** Every month lists the births, deaths and their causes, who got sick, the food caught and eaten, and any random event.
9. **Random events.** About one month in four (a little more often on Hard) something happens: a storm makes animals sick and might break the divider or coop, a leak ruins some food, calm seas bring extra food, a crate floats by with medicine, or a rainbow cheers up a sick animal.
10. **Difficulty levels.** Easy, Normal or Hard change the food, medicine, sickness, predator and event numbers. On Easy, the divider and coop come already built.
11. **Warnings.** The status bar warns you about sick animals, predators that are about to start hunting, low food, and a nearly full ark. It also lists every species that's down to its last male or last female.
12. **Balanced babies.** A baby is more likely to be whichever gender its species is short on, so one unlucky litter doesn't end the game.
13. **Voyage stats.** When the game ends, you see the months survived, babies born, deaths by cause, animals released, the most animals on board at once, and the final count of each species. Winners also get a rating from Noah.
14. **Safe saving and loading.** Quitting asks if you want to save. A missing or damaged save file gets a message instead of crashing the game.
15. **Input checking.** Letters, out-of-range numbers and blank lines get asked again instead of breaking the menus.
16. **Help in the game.** A new game starts with a short explanation of how to win and lose, and option 9 shows the How to Play screen at any time.

## Difficulty numbers

| | Easy | Normal | Hard |
|---|---|---|---|
| Starting food | 450 | 380 | 320 |
| Food caught each month | 40-60 | 32-52 | 24-42 |
| Starting medicine | 10 | 8 | 6 |
| Chance a healthy animal gets sick (per month) | 1% | 2% | 2% |
| Chance an untreated sick animal dies (per month) | 15% | 18% | 25% |
| Chance each grown predator eats (per month) | 10% | 20% | 30% |
| Random event chance (per month) | 25% | 25% | 30% |
| Divider or coop cost | 40 food | 50 food | 60 food |

## How the code is organized

- `Animal.h` / `Animal.cpp`: the `Animal` base class and the `Mammal`, `Bird` and `Fish` classes that inherit from it. Each kind overrides the virtual functions for its birth cycle, whether it can be released, and what happens when you try.
- `Ark.h` / `Ark.cpp`: the `Ark` class. It holds all the animals in a vector of `Animal` pointers and runs everything that happens in a month, plus saving and loading.
- `main.cpp`: the main menu, the game menu and all the input.
