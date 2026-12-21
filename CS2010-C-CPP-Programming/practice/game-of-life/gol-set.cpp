#include <vector>
#include <ncurses.h>
#include <cstring>
#include <iostream>
#include <unistd.h>
#include <array>
#include <set>

using namespace std;

using CELL = array < int,2 >;
using BOARD = set < CELL >;

const int NROW = 24;
const int NCOL = 80;
const int NGEN = 25;

bool isAlive( const BOARD &m, int r, int c ) {
	return m.find(CELL{r,c}) != m.end();
}

int countNeighbour(const BOARD &m, int r, int c) {
	int offc[] = {-1,0,+1,+1,+1,0,-1,-1};
	int offr[] = {-1,-1,-1,0,+1,+1,+1,0};
	int cnt = 0;
	for (int n =0; n<8; n++) {
		int currC = c + offc[n];
		int currR = r + offr[n];
		if (( currR > 0 && currR <NROW ) &&
		        ( currC > 0 && currC < NCOL) &&
		        (isAlive(m,currR,currC)))   // cell is alive
			cnt++;
	}
	return cnt;
}

int
main ()
{
	MEVENT event;

	BOARD curr;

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
					if (isAlive(curr,event.y,event.x))  curr.erase(CELL{event.y,event.x});
					else curr.insert(CELL{event.y,event.x});
					mvprintw(event.y, event.x, isAlive(curr,event.y,event.x)?"X":" ");
				}
			break;
		case 'g' :
			goto end;
		}
	}
end:
	endwin ();
	BOARD next;
	for (int i=0; i < NGEN; i++) {
		for (int row =0; row < NROW; row++) {
			for (int col=0; col < NCOL; col++) {
				int nCnt = countNeighbour(curr,row,col);
				if (isAlive(curr,row,col))
				{
					if ((nCnt ==2 || nCnt == 3)) next.insert(CELL{row,col});
				}
				else //DEAD
					if(nCnt ==3)  next.insert(CELL{row,col});
			}
		}

		for (auto r = 0; r < NROW; r++)
			for (auto c = 0; c < NCOL; c++)
			{
				mvprintw (r, c, "%c", isAlive(next,r,c) ? 'X' : ' ');
			}
		curr = next;
		next.clear();
		refresh ();
		usleep(100000);
	}
	endwin ();
	return 0;

}


