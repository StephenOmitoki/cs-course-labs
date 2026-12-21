#include <iostream>
#include <cstdlib>
#include <ctime>



int playerBalance = 100;
int betAmount = 0;
int targetPoint = 0;

// Simulate the roll of two dice
int rollDice() {
	int die1 = rand() % 6 + 1;
	int die2 = rand() % 6 + 1;
	int sum = die1 + die2;
	std::cout << "Player rolled " << die1 << " + " << die2 << " = " << sum << "\n";
	return sum;
}

// When the player wins
void playerWins() {
	std::cout << "Player wins\n\nYou won " << betAmount
	          << " credits. Your new balance is " << (playerBalance + (betAmount * 2))
	          << " credits\n\n";

	playerBalance += betAmount * 2;  // Add winnings (double the wager)
	betAmount = 0;
	targetPoint = 0;
}

// When the player loses
void playerLoses() {
	std::cout << "Player loses\n\nYou lost " << betAmount
	          << " credits. Your new balance is " << playerBalance << " credits\n\n";
	betAmount = 0;
	targetPoint = 0;
}

//game
int playGame() {
	std::cout << "You wagered " << betAmount << " credits.\n";
	int currentThrow = rollDice();

	// Check if the player wins or loses on the first roll
	if (currentThrow == 7 || currentThrow == 11) {
		playerWins();
		return 0;
	} else if (currentThrow == 2 || currentThrow == 3 || currentThrow == 12) {
		playerLoses();
		return 0;
	} else {
		targetPoint = currentThrow;
		std::cout << "Your point is " << targetPoint << "\n";
	}

	// Continue rolling until the player rolls the point or 7
	bool finished = false;
	do {
		currentThrow = rollDice();
		if (currentThrow == targetPoint) {
			playerWins();
			return 0;
		} else if (currentThrow == 7) {
			playerLoses();
			return 0;
		}
	} while (!finished);

	return 0;
}


