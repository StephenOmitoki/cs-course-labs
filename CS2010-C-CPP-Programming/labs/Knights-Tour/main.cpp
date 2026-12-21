#include <iostream>
#include <vector>

//The Board is a 2D matrix of a vector of vectors
using Board = std::vector<std::vector<int>>;

//extern my functions from knight.cpp
extern bool isValid(int x, int y, int n, const Board &board);
extern int countMoves(int x, int y, int n, const Board &board);
extern bool nextMove(int &x, int &y, int n, Board &board);
extern void printBoard(const Board &board, int n);

int main() {

	while(true) {
		int n, startX, startY; //size of board, starting row and starting column
		char choice;

		std::cout << "Enter board size (or -1 to quit): ";
		std::cin >> n;

		if (n == -1) break; //quit
		//board size cannot be negative or 0
		if (n <= 0) {
			std::cout << "Error: board size must be positive!\n";
			continue; //loop back to ask again
		}

		std::cout << "Enter starting row: ";
		std::cin >> startX;
		std::cout << "Enter starting column: ";
		std::cin >> startY;

		//starting position cannot be outside the board
		if(startX < 0 || startX >= n || startY < 0 || startY >= n ) {
			std::cout << "Error: starting position is outside the board!\n";
			continue; //loop back to ask again
		}


		//Initialize board
		Board board(n, std::vector<int>(n, -1)); // board is now a n x n matrix all initialized to -1(unvisited)
		board[startX][startY] = 0; // starting position, first move->(0), this cell is now visited, others are -1

		int x = startX, y = startY; //local variables for current position of the knight


		//knight move loop
		for (int step = 1; step < n * n; step++) { //second move up to full board
			if (!nextMove(x, y, n, board)) //if no valid move, break out of the loop
				break;
			board[x][y] = step; //marks current square as visited and store the move number
		}

		std::cout << "\nKnight's Tour solution:\n";
		printBoard(board, n);

		std::cout << "\nDo you want to try another board? (y/n): ";
		std::cin >> choice;
		if (choice != 'y' && choice != 'Y') break;
	}
	std::cout << "Program ended.\n";

	return 0;
}
