#include <iostream>
#include <vector>

// Type aliases
using Board = std::vector<std::vector<int>>;
using Coord = std::pair<int, int>;

// Possible knight 8 moves
const int moveX[8] = {2, 1, -1, -2, -2, -1, 1, 2}; /* two squares in one direction */
const int moveY[8] = {1, 2, 2, 1, -1, -2, -2, -1}; /* and one square in the perpendicular direction */

//check if the row and the column we want to move to is inside the board
bool isValid(int x, int y, int n, const Board &board) {
	return (x >= 0 && y >= 0 && x < n && y < n && board[x][y] == -1); //and the destination square is still unvisited
}

//How many onward moves the knight can make?
int countMoves(int x, int y, int n, const Board &board) {
	int count = 0; //initialize count
	for (int i = 0; i < 8; i++) {
		int newX = x + moveX[i]; // current position + possible knight moves
		int newY = y + moveY[i]; // for both x and y
		if (isValid(newX, newY, n, board)) //check if valid
			count++; //do the count
	}
	return count; //return number of onward moves
}

bool nextMove(int &x, int &y, int n, Board &board) {
	int minDegree = 9; //to store the smallest number of onward moves found so far
	Coord nextPos = {-1, -1}; //to mark the coordinates of next best square found

	for (int i = 0; i < 8; i++) { //loop over the 8 possible knight moves
		int newX = x + moveX[i]; //newX and newY are the coordinates the knight would land on
		int newY = y + moveY[i]; //if it moves with moveX[i],moveY[i]
		if (isValid(newX, newY, n, board)) { //check if valid
			int degree = countMoves(newX, newY, n, board); //onward move count

			//compare and pick the smallest
			if (degree < minDegree) {  //onward move < 9
				minDegree = degree; //update smallest number of onward moves
				nextPos = {newX, newY}; //next best square found
			}
		}
	}

//if no move found, return false
	if (nextPos.first == -1)
		return false;
//if move found, update references of x and y and return true to caller
	x = nextPos.first;
	y = nextPos.second;
	return true;
}

void printBoard(const Board &board, int n) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++)
			std::cout << board[i][j] << " ";
		std::cout << "\n";
	}
}
