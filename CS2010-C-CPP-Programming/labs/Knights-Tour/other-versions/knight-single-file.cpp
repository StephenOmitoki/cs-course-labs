#include <iostream>
#include <vector>

// Type aliases
using Board = std::vector<std::vector<int>>;
using Coord = std::pair<int, int>;

// Possible knight moves
const int moveX[8] = {2, 1, -1, -2, -2, -1, 1, 2};
const int moveY[8] = {1, 2, 2, 1, -1, -2, -2, -1};

// Check if a move is valid
bool isValid(int x, int y, int n, const Board &board) {
	return (x >= 0 && y >= 0 && x < n && y < n && board[x][y] == -1);
}

// Count valid moves from a position
int countMoves(int x, int y, int n, const Board &board) {
	int count = 0;
	for (int i = 0; i < 8; i++) {
		int newX = x + moveX[i];
		int newY = y + moveY[i];
		if (isValid(newX, newY, n, board))
			count++;
	}
	return count;
}

// Pick the next move using Warnsdorff’s rule
bool nextMove(int &x, int &y, int n, Board &board) {
	int minDegree = 9;
	Coord nextPos = {-1, -1};

	for (int i = 0; i < 8; i++) {
		int newX = x + moveX[i];
		int newY = y + moveY[i];
		if (isValid(newX, newY, n, board)) {
			int degree = countMoves(newX, newY, n, board);
			if (degree < minDegree) {
				minDegree = degree;
				nextPos = {newX, newY};
			}
		}
	}

	if (nextPos.first == -1)
		return false;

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

int main() {
	int n, startX, startY;
	std::cout << "Enter board size: ";
	std::cin >> n;
	std::cout << "Enter starting row: ";
	std::cin >> startX;
	std::cout << "Enter starting column: ";
	std::cin >> startY;

	Board board(n, std::vector<int>(n, -1));
	board[startX][startY] = 0; // starting position

	int x = startX, y = startY;

	for (int step = 1; step < n * n; step++) {
		if (!nextMove(x, y, n, board))
			break;
		board[x][y] = step;
	}

	std::cout << "\nKnight's Tour solution:\n";
	printBoard(board, n);

	return 0;
}
