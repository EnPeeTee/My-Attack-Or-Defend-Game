#include <iostream>
#include <ctime>

class Character{
    public:
        std::string name;
        int hpStat;
        int atkStat;
        int defStat;

    Character(std::string name, int hpStat, int atkStat, int defStat){
        this->name = name;
        this->hpStat = hpStat;
        this->atkStat = atkStat;
        this->defStat = defStat;
    }
};

int npcDecision(Character &npc);
void displayStats(Character &player);
void attack(Character &player, Character &npc);
void npcAttack(Character &npc, Character &player, bool playerDefend);
void npcDialogue();

int main(){
    // Characters:
    Character player("Player", 25, 5, 5);
    Character npc("Dummy T", 50, 2, 8);

    std::string startGame;
    char input;

    std::cout << '\n';
    std::cout << "**************************************\n";
    std::cout << "Welcome to my game!\n";
    std::cout << "The rules are simple.\n";
    std::cout << "Your objective is to defeat the enemy!\n";
    std::cout << "**************************************\n";

    std::cout << "Input 'start' to begin: ";
    std::cin >> startGame;
    std::cout << "**************************************\n";

    if(startGame == "start"){
        std::cout << '\n';
        std::cout << "Hey you swindling adventurer, come back here!\n";
        std::cout << "You're late on your payment, and now it's time for some reprecussions\n";
        std::cout << '\n';
        std::cout << npc.name << " jumps you!\n";
        std::cout << '\n';

        do{
            int npcAction = npcDecision(npc);
            npcDialogue();
            
            std::cout << "-------------------------------------------------------\n";
            std::cout << "Your Health Points: " << player.hpStat << '\n';
            std::cout << "It's Your Turn To Move!\n";
            std::cout << "Inputs | 'a' to Attack | 'd' to Defend | 's' for Status\n";
            std::cin >> input;
            std::cout << "-------------------------------------------------------\n";

            switch (input){
                case 'a':
                    attack(player, npc);
                    if(npcAction){
                        npcAttack(npc, player, false);
                    }
                    break;
                case 'd':
                    if(npcAction){
                        npcAttack(npc, player, true);
                    }
                    break;
                case 's':
                    displayStats(player);
                    break;
                default:
                    std::cout << "invalid input";
                    break;
            }
        }while(npc.hpStat > 0 && player.hpStat > 0);

        if(player.hpStat <= 0){
            std::cout << "Your Health Points dropped too " << player.hpStat << "...\n";
            std::cout << "You were defeated...";
        }
        else{
            std::cout << "You win!";
        }
    }
    
    return 0;
}


int npcDecision(Character &npc){
    srand(time(NULL));
    enum Action{rest, atk};
    int npcAction = (rand() % 2);

    std::cout << npc.name << "'s Health Points: " << npc.hpStat << '\n';

    switch (npcAction){
        case rest:
            std::cout << npc.name << " is resting!\n";
            break;
        case atk:
            std::cout << npc.name << " is planning to attack this turn!\n";
            break;
    }

    return npcAction;
}

void displayStats(Character &player){
    std::cout << "---Stats---\n";
    std::cout << "Name: " << player.name << '\n';
    std::cout << "Health Points: " << player.hpStat << '\n';
    std::cout << "Attack Points: " << player.atkStat << '\n';
    std::cout << "Defense Points: " << player.defStat << '\n';
    if(player.hpStat < player.hpStat/4){
        std::cout << "Your Health is low...\n";
        std::cout << "Caution is adviced...\n";
    }
    std::cout << "-----------\n";
}

void attack(Character &player, Character &npc){
    srand(time(NULL));
    
    int dmgRoll = (rand() % 6) * player.atkStat;                                    // Damage value
    int dmgDone = dmgRoll - npc.defStat;                                            // Damage done to Npc
    if(dmgDone < 0){
        dmgDone = 0;
    }
    npc.hpStat = npc.hpStat - dmgDone;                                              // Npc's lost hp

    std::cout << '\n';
    std::cout << "Your Damage Roll: " << dmgRoll << '\n' << npc.name << " Blocked with " << npc.defStat << " Points of defense!\n"; 
    std::cout << npc.name << " took a total of " << dmgDone << " damage!\n";
    std::cout << "Enemy Health Points:" << npc.hpStat << "\n";
    std::cout << '\n';
}

void npcAttack(Character &npc, Character &player, bool playerDefend = false){
    srand(time(NULL));
    
    int dmgRoll = (rand() % 6) * npc.atkStat;                                       // Damage value
    int dmgDone = dmgRoll - (playerDefend ? player.defStat : 0);                    // Damage done to Player
    if(dmgDone < 0){
        dmgDone = 0;
    }
    player.hpStat = player.hpStat - dmgDone;                                        // Player's lost hp

    std::cout << '\n';
    std::cout << "Now you've done it!\n";
    std::cout << npc.name << " attacked you!\n";
    std::cout << '\n';
    if(playerDefend){
        std::cout << npc.name << "'s Damage Roll: " << dmgRoll << '\n' << player.name << " Blocked with " << player.defStat << " Points of defense!\n";
    }
    else{
        std::cout << npc.name << "'s Damage Roll: " << dmgRoll << '\n' << player.name << " didn't block the hit...\n";
    }
    std::cout << "You take " << dmgDone << " points of damage...\n";
    std::cout << '\n';
}

void npcDialogue(){
    srand(time(NULL));
    std::string dialogues[] = {
                                "Damn Brat!",
                                "Come give me a real challenge!",
                                "A rat like you deserves the garbage dealt to you!"
                              };
    int rngDialogue = rand() % (sizeof(dialogues)/sizeof(dialogues[0]));
    
    std::cout << dialogues[rngDialogue] << '\n';
}