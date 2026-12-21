#include <iostream>
#include <vector>

const int V = 6;

using adjMatrix = std::vector<std::vector<int>>;

void initadjMatrix(adjMatrix& adjMatrix) {
	for(auto i = 0; i < V; i++) {
		for(auto j = 0; j < V; j++) {
			adjMatrix[i][j] = 0;

		}
	}
}

void addEdge(adjMatrix& adjMatrix, int u, int v) {
	adjMatrix[u][v] = 1;
	adjMatrix[v][u] = 1;
}

void printadjMatrix(const adjMatrix& adjMatrix) {
	for(auto i = 0; i < V; i++) {
		for(auto j = 0; j < V; j++) {
			std::cout << adjMatrix[i][j] << " ";

		}
		std::cout << std::endl;
	}
}

int main() {

	adjMatrix adjMatrix(V, std::vector<int>(V, 0));

	initadjMatrix(adjMatrix);

	addEdge(adjMatrix, 0, 3);
	addEdge(adjMatrix, 0, 4);
	addEdge(adjMatrix, 1, 4);
	addEdge(adjMatrix, 1, 5);
	addEdge(adjMatrix, 1, 2);
	addEdge(adjMatrix, 2, 5);
	addEdge(adjMatrix, 2, 3);
	addEdge(adjMatrix, 3, 5);
	addEdge(adjMatrix, 4, 5);

	printadjMatrix(adjMatrix);






	return 0;
}