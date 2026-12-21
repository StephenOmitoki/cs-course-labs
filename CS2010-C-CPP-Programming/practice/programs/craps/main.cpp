#include <iostream>
#include <cstdlib>
#include <ctime>

extern int playerBalance;
extern int betAmount;
extern int targetPoint;

extern int playGame();

int main() {
	srand(time(NULL)); // Seed for random number generation
	char ans;
	bool done = false;

	while (!done) {
		// Prompt for wager amount
		do {
			std::cout << "You have " << playerBalance << " credits. How much credits will you wager? ";
			std::cin >> betAmount;
			if (betAmount <= 0 || betAmount > playerBalance) {
				std::cout << "You cannot wager that.\n\n";
			}
		} while (betAmount <= 0 || betAmount > playerBalance);

		// Deduct wager from player's balance
		playerBalance -= betAmount;

		// Play the game
		playGame();

		// Check if the player is out of credits
		if (playerBalance == 0) {
			std::cout << "You are out of credits - game over!\n";
			break;
		}

		// Ask if the player wants to play again
		std::cout << "Play again (y/n)? ";
		std::cin >> ans;

		if (ans == 'n' || ans == 'N') {
			done = true; // End the loop, the game is over
		} else if (ans == 'y' || ans == 'Y') {
			done = false;  // Continue playing (loop will keep running)
		} else {
			// If the input is not 'y' or 'n', continue prompting the player
			std::cout << "Invalid input. Please enter 'y' to play again or 'n' to quit.\n";
		}
	}

	return 0;
}

