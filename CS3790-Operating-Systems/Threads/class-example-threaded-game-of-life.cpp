#include <vector>
#include <ncurses.h>
#include <cstring>
#include <iostream>
#include <unistd.h>
#include <array>
#include <utility>
#include <fstream>
#include <thread>

using namespace std;

using VEC = vector < int >;
using BOARD = vector < VEC >;
using RANGE = pair<int,int>;
using TH_POOL = vector<thread>;

const int ALIVE = 1;
const int DEAD = 0;

int NROW;
int NCOL;
int NGEN;

BOARD curr;
BOARD nextG;

ofstream debug;

int countNeighbour(const BOARD &m, int r, int c) {
    array<int,8> offc = {-1,0,+1,+1,+1,0,-1,-1};
    array<int,8> offr = {-1,-1,-1,0,+1,+1,+1,0};
    int cnt = 0;
    for (int n =0; n< offc.size(); n++) {
        int currC = c + offc[n];
        int currR = r + offr[n];
        if (( currR > 0 && currR < NROW ) &&
            ( currC > 0 && currC < NCOL) &&
            (m[currR][currC] == ALIVE))
            cnt++;
    }
    return cnt;
}

void computeNextGen( RANGE r,RANGE c) {
    debug << this_thread::get_id() << '\n';
       for (int row =r.first; row < r.second; row++) {
         for (int col=c.first; col < c.second; col++) {
             int nCnt = countNeighbour(curr,row,col);
             if (curr[row][col] == ALIVE) 
                 nextG[row][col] = ((nCnt ==2 || nCnt == 3) ?ALIVE :DEAD);
             else //DEAD
                nextG[row][col] = (nCnt ==3? ALIVE : DEAD);
            }
       }
}

int
main (int argc,char *argv[])
{
  MEVENT event;
  
  debug.rdbuf()->pubsetbuf(0,0);
  debug.open("debug");
  
  if (argc != 4) {
      std::cout << "Usage : " << argv[0] << " M N MAX" << std::endl;
      return -1;
  }
  
  NROW = NCOL = atoi(argv[1]);
  int N = atoi(argv[2]);
  NGEN = atoi(argv[3]);

  curr.resize(NROW,VEC(NCOL,0));
  nextG.resize(NROW,VEC(NCOL,0));

  initscr ();
  noecho();
  cbreak();
  keypad(stdscr, TRUE);
  curs_set(0);
  mouseinterval(3);
  mousemask(ALL_MOUSE_EVENTS, NULL);
  while(1)
        {
            int c = getch();
                switch(c)
                {
                    case KEY_MOUSE:
                            if(getmouse(&event) == OK)
                                    if(event.bstate & BUTTON1_PRESSED)
                                    {
                                        curr[event.y][event.x] = (++curr[event.y][event.x]) % 2;  
                                        mvprintw(event.y, event.x, curr[event.y][event.x]?"X":" ");
                                    }
                     break;
                     case 'g' : goto end;
                }
        }
end:

 
  for (int i=0; i < NGEN; i++) {
      TH_POOL pool;
      int delta = NROW/N;
      int baseR=0;
      for (int thr=0; thr < N; thr++) {
        RANGE r = make_pair(baseR,(baseR+delta));
//        debug << r.first << " " << r.second<< '\n';
        int baseC = 0;
        for (int thc=0; thc < N; thc++) {
            RANGE c = make_pair(baseC,(baseC+delta));
//            debug << c.first << " " << c.second<< '\n';            
            pool.push_back(thread(computeNextGen,r,c));
            baseC += delta;
        }
        baseR += delta;
      }
      
    for (auto &th : pool)    
        th.join();
        
    for (auto y = 0; y < NROW; y++)
     for (auto x = 0; x < NCOL; x++)
      {
        mvprintw (y, x , "%c", nextG[y][x] ? 'X' : ' ');
      }
    curr = nextG;
    refresh ();
    usleep(100000);

  }
  endwin (); 
  return 0;
}


