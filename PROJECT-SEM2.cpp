#include <iostream>
#include <conio.h>  
#include <windows.h> 
using namespace std;

int xposball, yposball;
int player1, player2;
int ballDirX = 1, ballDirY = 1;
int points_p1 = 0, points_p2 = 0;
bool OVER = false;


class DRAW{
	
	public:
		int length;
		int breadth;
		DRAW(int a,int b){
			length=a;
			breadth=b;
		}
	void FANDP() {
	system("cls");
    for (int i = 0; i < length + 2; i++) cout << "#";
    cout << "\n";

    for (int y = 0; y < breadth; y++) {
        cout << "#";
        for (int x = 0; x < length; x++) {
            if (x == 1 && y == player1) cout << "|"; 
            else if (x == 1 && y == player1 + 1) cout << "|";
            else if (x == 1 && y == player1 + 2) cout << "|";
            else if (x == length - 2 && y == player2) cout << "|"; 
            else if (x == length - 2 && y == player2 + 1) cout << "|";
            else if (x == length - 2 && y == player2 + 2) cout << "|";
            else if (x == xposball && y == yposball) cout << "O"; 
            else cout << " ";
        }
        cout << "#\n";
    }

    for (int i = 0; i < length + 2; i++) cout << "#";
    cout << "\nScore 1: " << points_p1 << " | Score 2: " << points_p2 << "\n";
}
};

void Cursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(consoleHandle, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &cursorInfo);
}
void Input(DRAW x) {
	top:
    if (_kbhit()) {
        char key = _getch();

        
        if (key == 'w' && player1 > 0) player1--;
        if (key == 's' && player1 < x.breadth - 3) player1++;

        
        if (key == 72 && player2 > 0) player2--; 
        if (key == 80 && player2 < x.breadth - 3) player2++; 

        if (key == 'x'){
        char l= _getch();
		if (l == 'x')
		OVER = true;
		else
		goto top;
		}
    }
}
void Logic(DRAW x) {
    xposball += ballDirX;
    yposball += ballDirY;

   
    if (yposball == 0 || yposball == x.breadth - 1)
        ballDirY = -ballDirY;

    
    if (xposball == 2) {
        if (yposball >= player1 && yposball <= player1 + 2)
            ballDirX = -ballDirX;
    }

    
    if (xposball == x.length - 3) {
        if (yposball >= player2 && yposball <= player2 + 2)
            ballDirX = -ballDirX;
    }

    if (xposball <= 0) {
        points_p2++;
        xposball = x.length / 2;
        yposball = x.breadth / 2;
        ballDirX = 1;
    }

    if (xposball >= x.length - 1) {
        points_p1++;
        xposball = x.length / 2;
        yposball = x.breadth / 2;
        ballDirX = -1;
    }
}


int main() {

	DRAW x(30,13);
    xposball = x.length / 2;
    yposball = x.breadth / 2;
    player1 = x.breadth / 2 - 1;
    player2 = x.breadth / 2 - 1;
	Cursor();
    while (!OVER) {
    	
        x.FANDP();
        Input(x);
        Logic(x);
        Sleep(80);
    }

    cout << "Game Over! Final Score - Player 1: " << points_p1 << ", Player 2: " << points_p2 <<endl;
    return 0;
}

