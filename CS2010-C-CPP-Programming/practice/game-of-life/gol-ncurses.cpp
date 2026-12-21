#include <vector>
#include <ncurses.h>
#include <cstring>
#include <iostream>
#include <unistd.h>
#include <array>

using namespace std;

using VEC = vector < int >;
using BOARD = vector < VEC >;

const int NROW = 24;
const int NCOL = 80;
const int NGEN = 50;
const int ALIVE = 1;
const int DEAD = 0;

int countNeighbour(const BOARD &m, int r, int c) {
    array<int,8> offc = {-1,0,+1,+1,+1,0,-1,-1};
    array<int,8> offr = {-1,-1,-1,0,+1,+1,+1,0};
    int cnt = 0;
    for (int n =0; n< offc.size(); n++) {
        int currC = c + offc[n];
        int currR = r + offr[n];
        if (( currR > 0 && currR <NROW ) &&
            ( currC > 0 && currC < NCOL) &&
            (m[currR][currC] == ALIVE))
            cnt++;
    }
    return cnt;
}

int
main ()
{
  MEVENT event;

  BOARD curr(NROW,VEC(NCOL,0));
   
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
      BOARD next;
      for (int row =0; row < NROW; row++) {
         VEC r;
         for (int col=0; col < NCOL; col++) {
             int nCnt = countNeighbour(curr,row,col);
             if (curr[row][col] == ALIVE) 
                 r.push_back((nCnt ==2 || nCnt == 3) ?ALIVE :DEAD);
             else //DEAD
                r.push_back(nCnt ==3? ALIVE : DEAD);
         }
         next.push_back(r);
      }
    
    for (auto y = 0; y < NROW; y++)
     for (auto x = 0; x < NCOL; x++)
      {
        mvprintw (y, x , "%c", next[y][x] ? 'X' : ' ');
      }
    curr = next; 
    refresh ();
    usleep(100000);
  }
  endwin (); 
  return 0;
}


