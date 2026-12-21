#include <iostream>
#include <vector>

int main(){
    int vertices  = 3;
    
    int matrix [3][3] = {
        {0,0,0},
        {0,0,0},
        {0,0,0}
    };
    
    int numEdges;
    std::cout << "How many edges? ";
    std::cin >> numEdges;
    
    std::cout << "Enter edges : ";
    for (int i = 0; i < numEdges; i++){
        int from, to;
        std::cout << "Edge " << i + 1  << ": ";
        std::cin >> from >> to;
        
        matrix[from][to] = 1;
        
    }
    std::cout << std::endl;
    std::cout << "Adjacency Matrix: " << std::endl;
    for (int row  = 0; row < vertices; row++){
        for (int col = 0; col < vertices; col++){
            std::cout << matrix[row][col] << " ";
        }
        std::cout << "\n";
    }
    
    
    
    
    return 0;
}