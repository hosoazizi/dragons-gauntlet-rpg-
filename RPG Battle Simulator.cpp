// MADE WITH LOVE HOSSEIN AZIZI 6/20/2026 ENJOY :)

//Libaries:
#include <iostream>
#include <ctime>   // time, time_t
#include <cstdlib> // srand
using namespace std;

//GLOBAL INTS:

static int MHP = 90, MHP2 = 130, MHP3 = 200, stage = 1;

//Prototypes:

static void showWelcome();

int getPlayerChoice();

void playerAttack(bool &);

void monsterAttack(int & );

void playerHeal(int &);

void specialAttack();
// Main code:
int main() {
	srand(time(0));
	showWelcome();
	int mainPC, PHP = 100;
	bool game = true;
	while (game){
		mainPC = getPlayerChoice();
		switch (mainPC) {
		case 1:
			playerAttack(game);
			break;
		case 2:
			playerHeal(PHP);
			break;
		case 3:
			specialAttack();
			break;
		}
		monsterAttack(PHP);
	}
	return 0;
}
// Functions:
void playerAttack(bool &a) {
	int PDM = (rand() % 16) + 5;
	char countinue;
	if (PDM >= 7 && PDM <= 10) {
		cout << "*************************\nCritical hit!!your damage doubled up\n\n";
		PDM *= 2;
	}
	MHP -= PDM;
	if (MHP <= 0)
		MHP = 0;
	if (MHP > 0) {
		cout << "You attacked the enemy!\nDamage dealt: " << PDM << "\n\nGoblin HP: " << MHP << "\n*************************\n";
		return;
	}
	else if (MHP == 0 && stage == 1) {
		++stage;
		cout << "Congratulations on beating the forest Goblin. You want to proceed to the next island and fight the woodland orc?(y/n)\n";
		cin >> countinue;
		if (countinue == 'y' || countinue == 'Y') {
			return;
		}
		else if (countinue == 'n' || countinue == 'N') {
			cout << "bye Hero. See you soon!\n";
			a = false;
			return;
		}
	}
	if (stage == 2) {
		MHP2 -= PDM;
		if (MHP2 < 0)
			MHP2 = 0;
		if (MHP2 > 0) {
			cout << "You attacked the enemy!\nDamage dealt: " << PDM << "\n\nOrc HP: " << MHP2 << "\n*************************\n";
			return;
		}
		if (MHP2 == 0) {
			++stage;
			cout << "Congratulations on beating the woodland orc you are a true hero. You want to proceed to the next island and fight the DRAGON the king of the worlds?(y/n)\n";
			cin >> countinue;
			if (countinue == 'y' || countinue == 'Y') {
				return;
			}
			else {
				cout << "bye Hero. See you soon!\n";
				a = false;
				return;
			}
		}
	}
	if (stage == 3) {
		MHP3 -= PDM;
		if (MHP3 < 0)
			MHP3 = 0;
		if (MHP3 > 0) {
			cout << "You attacked the enemy!\nDamage dealt: " << PDM << "\n\nDRAGON HP: " << MHP3 << "\n*************************\n";
			return;
		}
		if (MHP3 == 0) {
			cout << "Congratulations on beating the DRAGON you are a true hero.The world is now at peace because of you thanks for your dedication HERO bye\n";
			a = false;
			return;
		}
	}
}
static int getPlayerChoice() {
	static int PC, first = 0;//PC = Players choice
	if (first == 0) {
		++first;
	get1:
		cout << "Choose your action:\n\n" << "1. Attack\nEnter 1 to attack:";
		cin >> PC;
		if (PC >= 2) {
			cout << "wrong number budy!!\n\n";
			goto get1;
		}
		return PC;
	}
get:
	cout << "Choose your action:\n\n" << "1. Attack\n2. Heal\n3.SPECIAL ATTACK\n\nwhats your choice:";
	cin >> PC;
	if (PC > 3) {
		cout << "wrong number budy!!\n\n";
		goto get;
	}
	return PC;
}

void monsterAttack(int& playerHP) {
	cout << "The monster attacked you!\n\n";
	int MDM = (rand() % 16) + 5;
	playerHP -= MDM;
	if (playerHP < 0)
		playerHP = 0;
	cout << "Damage taken: " << MDM << "\n\nYour HP: " << playerHP << "\n*************************\n";
	if (playerHP <= 0) {
		cout << "You have been defeated by the monster. Game over.\n";
		exit(0);
	}
}

void playerHeal(int& playerHP) {
	static int limit = 6;
	if (limit <= 0) {
		cout << "You have used all your heals! You can't heal anymore.\n\n";
		return;
	}
	if (playerHP >= 100) {
		cout << "Your HP is already full! You can't heal.\n\n";
		return;
	}
	if (limit >= 1){
	int healAmount = (rand() % 21) + 10;
	playerHP += healAmount;
	if (playerHP > 100)
		playerHP = 100; // Cap HP at 100
	--limit;
	cout << "You healed yourself!\n\nHeal amount: " << healAmount << "\n\nYour HP: " << playerHP << "\nyour remaining health use: " << limit << "\n\n";
}
}

void specialAttack() {
	static int remainingSpecialAttacks = 3; // Limit the number of special attacks
	int speacialDMG = (rand() % 31) + 20; // Special attack damage between 20 and 50
	if (remainingSpecialAttacks <= 0) {
		cout << "You have used all your special attacks! You can't use it anymore.\n\n";
		return;
	}
	if (remainingSpecialAttacks >= 1) {
		--remainingSpecialAttacks;
		if (stage == 1) {
			MHP -= speacialDMG;
			if (MHP < 0)
				MHP = 0;
		}
		else if (stage == 2) {
			MHP2 -= speacialDMG;
			if (MHP2 < 0)
				MHP2 = 0;
		}
		else if (stage == 3) {
			MHP3 -= speacialDMG;
			if (MHP3 < 0)
				MHP3 = 0;
		}
		if (MHP <= 0 && stage == 1) {
			MHP = 0;
			cout << "Congratulations on beating the forest Goblin. You want to proceed to the next island and fight the woodland orc?(y/n)\n";
			char countinue;
			cin >> countinue;
			if (countinue == 'y' || countinue == 'Y') {
				return;
			}
			else if (countinue == 'n' || countinue == 'N') {
				cout << "bye Hero. See you soon!\n";
				exit(0);
			}
		}
		else if (MHP2 <= 0 && stage == 2) {
			MHP2 = 0;
			cout << "Congratulations on beating the woodland orc you are a true hero. You want to proceed to the next island and fight the DRAGON the king of the worlds?(y/n)\n";
			char countinue;
			cin >> countinue;
			if (countinue == 'y' || countinue == 'Y') {
				return;
			}
			else {
				cout << "bye Hero. See you soon!\n";
				exit(0);
			}
		}
		else if (MHP3 <= 0 && stage == 3) {
			MHP3 = 0;
			cout << "Congratulations on beating the DRAGON you are a true hero.The world is now at peace because of you thanks for your dedication HERO bye\n";
			exit(0);
		}
		cout << "*************************\nYou used a special attack!\n\nDamage dealt: " << speacialDMG << "\n\nYour remaining special attacks: " << remainingSpecialAttacks << "\n*************************\n";
	}
}
static void showWelcome() {
	//this prints the welcome text:
	cout << "==================\n" << "RPG BATTLE SIMULATOR\n" << "==================\n\n" << "your HP: 100\n" << "monster HP: 90(Goblin)\n\n" << "THE BATTLE BEGINS!!!\n";
}