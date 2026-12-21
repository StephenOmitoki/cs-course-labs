#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using std::vector;
using std::string;

using VEC = vector <int>;
using BOARD = vector<VEC>;

const int NA = 9;

VEC r_off = { -2,-1,1,2,2,1,-1,-2};

VEC c_off = { 1,2,2,1,-1,-2,-2,-1};

void printMat( BOARD &b) {
    for (auto r : b) {
      for (auto e : r) std::cout << std::setw(2)<< e << " ";
      std::cout << '\n';
    }
}



int main()
{
    int N,r,c;
    std::cout << "Enter board size? ";
    std::cin >> N;
    BOARD b = BOARD(N,VEC(N,0));
    BOARD m = BOARD(N,VEC(N,0));
/*
 build matrix of all possible moves from (r,c)
 */
 
    for (int r =0 ; r <N; r++ )
        for (int c=0; c< N; c++) 
            for ( int k = 0; k < r_off.size(); k++)
                 if (r  + r_off[k] >=0 && r  + r_off[k] < N &&
                     c  + c_off[k] >=0 && c  + c_off[k] < N )
                       m[r][c]++;
     
    printMat(m);                  
    std::cout << "Enter starting position (r,c) ";
    std::cin >> r >> c;
    
    b[r][c] = 1;
    m[r][c]  = NA; 
    for (int move=2; move <=N*N ; move++) {
            int small= NA;  // no more than 8 possible choices
            int pos = 0;
            for ( int k = 0; k < r_off.size(); k++) 
            {
                int row= r  + r_off[k];
                int col = c  + c_off[k];
                 if (row >=0 && row < N &&
                     col >=0 && col < N ) {
                          int curr = m[row][col]  ;
                          if ( curr < small) {
                                small = curr;
                                pos = k;
                          }
                     }
            }
            if (small == NA) {
                std::cout << "dead end\n";
                printMat(b);
                exit(0);
            }
            r += r_off[pos];
            c += c_off[pos];
            b[r][c] = move;
            m[r][c] = NA;
            
            for ( int k = 0; k < r_off.size(); k++)  {
                 int row= r  + r_off[k];
                 int col = c  + c_off[k];
                 if ( row >=0 && row < N &&
                      col >=0 && col < N &&  m[row][col] != NA )  m[row][col]--;
            }
    }

    printMat(b);

    return 0;
}