#include <iostream>
#include <windows.h>
#include <ctime>
#include <conio.h>
#include <cmath>
#include <vector>
#include <string>
using namespace std;

void set_cursor(bool visible){ //hide cursor
	CONSOLE_CURSOR_INFO info;
	info.dwSize = 100;
	info.bVisible = visible;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}
void setConsoleSize(int WIDHT, int HEIGHT){
	HWND console = GetConsoleWindow();
	RECT r;
	GetWindowRect(console, &r);
	MoveWindow(console, r.left, r.top, WIDHT, HEIGHT, TRUE);
}
bool isNumber(const string& s){
	string::const_iterator it = s.begin();
	while (it != s.end() && isdigit(*it)) ++it;
	return !s.empty() && it == s.end();
}
void setConsoleFont(short x, short y, const wchar_t* fontName){
	CONSOLE_FONT_INFOEX cfi;
	cfi.cbSize = sizeof(cfi); 
	cfi.dwFontSize.X = x;
	cfi.dwFontSize.Y = y;
	cfi.FontFamily = FF_DONTCARE;
	cfi.FontWeight = FW_NORMAL;
	std::wcscpy(cfi.FaceName, fontName);
	SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
}
void color(WORD color, string text = "") {
	HANDLE a = GetStdHandle(STD_OUTPUT_HANDLE); 
	SetConsoleTextAttribute(a, color);
	if(text != "") {
		cout << text;
		SetConsoleTextAttribute(a, 120);
	}
	/*colours
		0. black
		1. blue
		2. green
		3. aqua
		4. red
		5. purple
		6. orange
		7. white
		8. grey
		9. intensified + blue
		10. intensified + green
		11. intensified + aqua
		12. intensified + red
		13. intensified + purple
		14. intensified + orange
		15. intensified + white
		16. blue_bg + black
	*/
}

void board(COORD bombTile[], int HEIGHT, int WIDTH, int bCount, vector<COORD> usedTiles,  vector<COORD> flagTiles, bool only_time, int curTime, bool game_over = false){
	if(!only_time){
		for(int i = 0; i < HEIGHT; i++){
			for(int j = 0; j < WIDTH; j++){
				bool isFlag = false;
				for(int k = 0, size = flagTiles.size(); k < size; k++){
					if(i == flagTiles[k].Y && j == flagTiles[k].X) isFlag = true;
				}
				if(!isFlag){
					bool isBomb = false;
					for(int k = 0; k < bCount; k++){
						if(i == bombTile[k].Y && j == bombTile[k].X) { 
							if(game_over){
								cout << '[';
								color(112, "X");
								cout << ']';
								Sleep(30);
							}
							//else color(112, "[#]"); // debug
							else cout << "[#]";
							isBomb = true;
							break;
						} 
					}
					if(!isBomb){
						int bC = 0;
						bool isShowed = false;
						for(int k = 0; k < bCount; k++){
							if(i+1	== bombTile[k].Y && j+1	== bombTile[k].X) bC++;
							if(i+1	== bombTile[k].Y && j	== bombTile[k].X) bC++;
							if(i+1	== bombTile[k].Y && j-1	== bombTile[k].X) bC++;
							if(i-1	== bombTile[k].Y && j+1	== bombTile[k].X) bC++;
							if(i-1	== bombTile[k].Y && j	== bombTile[k].X) bC++;
							if(i-1	== bombTile[k].Y && j-1	== bombTile[k].X) bC++;
							if(i	== bombTile[k].Y && j+1	== bombTile[k].X) bC++;
							if(i	== bombTile[k].Y && j-1	== bombTile[k].X) bC++;
						}
						for(int k = 0, size = usedTiles.size(); k < size; k++){
							if(usedTiles[k].Y == i && usedTiles[k].X == j){
								cout << '['; 
								switch(bC){
									case 0: cout << " "; break;
									case 1: color(113, "1"); break;
									case 2: color(114, "2"); break;
									case 3: color(124, "3"); break;
									case 4: color(113, "4"); break;
									case 5: color(116, "5"); break;
									case 6: color(115, "6"); break;
									case 7: color(112, "7"); break;
									case 8: color(125, "8"); break;
								} 
								cout << "]"; 
								isShowed = true;
							}
						}
						if(!isShowed) cout << "[#]";
					}
				}
				else {
					cout << "[";
					color(116, "?");
					cout << "]";
				}
			}
			if(i < HEIGHT-1) cout << "\n";
		}
	}
	color(112, "\nFLAG: "+to_string(bCount-flagTiles.size())+"  "+"TIME: "+to_string(curTime)+"   ");
}

bool uncover(short x, short y, vector<COORD>* flagTiles, vector<COORD>* usedTiles, COORD bombTile[], int bCount, int HEIGHT, int WIDTH)
{
	if(x < 0 || y < 0 || y >= HEIGHT || x >= WIDTH) return false;
	bool newPos = true, draw = false;
	for(int k = 0, size = usedTiles->size(); k < size; k++){
		if((*usedTiles)[k].X == x && (*usedTiles)[k].Y == y){
			newPos = false; 
			break;
		}
	} 
	for(int k = 0, size = flagTiles->size(); k < size; k++){
		if((*flagTiles)[k].X == x && (*flagTiles)[k].Y == y){
			flagTiles->erase(flagTiles->begin() + k);
			draw = true;
			break;
		}
	}
	if(newPos){
		usedTiles->push_back((COORD){x, y});
		draw = true;
		for(int k = 0; k < bCount; k++){
			if(y+1	== bombTile[k].Y && x+1	== bombTile[k].X) return draw;
			if(y+1	== bombTile[k].Y && x	== bombTile[k].X) return draw;
			if(y+1	== bombTile[k].Y && x-1	== bombTile[k].X) return draw;
			if(y-1	== bombTile[k].Y && x+1	== bombTile[k].X) return draw;
			if(y-1	== bombTile[k].Y && x	== bombTile[k].X) return draw;
			if(y-1	== bombTile[k].Y && x-1	== bombTile[k].X) return draw;
			if(y	== bombTile[k].Y && x+1	== bombTile[k].X) return draw;
			if(y	== bombTile[k].Y && x-1	== bombTile[k].X) return draw;
		}
		uncover(x  , y+1, flagTiles, usedTiles, bombTile, bCount, HEIGHT, WIDTH);
		uncover(x  , y-1, flagTiles, usedTiles, bombTile, bCount, HEIGHT, WIDTH);
		uncover(x+1, y  , flagTiles, usedTiles, bombTile, bCount, HEIGHT, WIDTH);
		uncover(x-1, y  , flagTiles, usedTiles, bombTile, bCount, HEIGHT, WIDTH);
	}
	return draw;
}

string lotOfBombErrorMessage = "A bombak szama nem lehet tobb mint a palya nagysaga!";
int main(){
	/*control: 
		b: flag
		enter: show tile
		arrow: move cursor
	*/
main_start:
	color(15);
	setConsoleFont(8, 16, L"Consolas");
	setConsoleSize(800, 400);
	SetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), ENABLE_EXTENDED_FLAGS);
	int HEIGHT = 10, WIDTH = 10, bCount = 10;
main_start_no_reset:
	system("CLS");
	string y_n;
	int y_n_found = -1; 
	while(y_n_found<0){
		cout << "Szia! Udvozollek a cmd aknakereso jatekaban!\nb: zaszlo\nnyilak: mozgas\nenter: terulet megjelenites\n\n" << "1) Start\n2) Bealitasok\n: ";
		cin >> y_n;
		if(y_n == "1") y_n_found = 1;
		else if(y_n == "2" ) y_n_found = 2;
		else {
			cout << "Csak 1 vagy 2!" << endl;
			Sleep(2000);
			system("CLS");
		}
	}
	system("CLS");
	while(y_n_found==2){
		string option;
		int option2;
		string sub_option = "";
		cout << "1) palya szelesseg = " << WIDTH << "\n2) palya magassag = "<< HEIGHT << "\n3) bomba szam (max: "<< HEIGHT*WIDTH-1<< ") = "<< bCount << "\n4) kilepes\n: ";
		cin >> option;
		if(isNumber(option)) option2 = stoi(option);
		else {
			cout << "Csak szamok!" << endl;
			Sleep(1000);
			continue;
		}
		switch(option2){
			case 1: 
				cout << "uj szelesseg: ";
				cin >> sub_option;
				if(isNumber(sub_option)) {
					if(bCount >= HEIGHT*stoi(sub_option)) {
						cout << lotOfBombErrorMessage << endl;
						Sleep(5000);
						system("CLS");
						continue;
					}
					else WIDTH = stoi(sub_option);
				}
				else {
					cout << "Csak szamok!" << endl;
					Sleep(1000);
					system("CLS");
					continue;
				} 
				system("CLS");
				break;
			case 2:
				cout << "uj magassag: ";
				cin >> sub_option;
				if(isNumber(sub_option)) {
					if(bCount >= stoi(sub_option)*WIDTH) {
						cout << lotOfBombErrorMessage << endl;
						Sleep(5000);
						system("CLS");
						continue;
					}
					else HEIGHT = stoi(sub_option);
				}
				else {
					cout << "Csak szamok!" << endl;
					Sleep(1000);
					system("CLS");
					continue;
				}
				system("CLS");
				break;
			case 3:
				cout << "uj bomba szam: ";
				cin >> sub_option;
				if(isNumber(sub_option)) {
					if(stoi(sub_option) >= HEIGHT*WIDTH) {
						cout << lotOfBombErrorMessage << endl;
						Sleep(5000);
						system("CLS");
						continue;
					}
					else bCount = stoi(sub_option);
				}
				else {
					cout << "Csak szamok!" << endl;
					Sleep(1000);
					system("CLS");
					continue;
				}
				system("CLS");
				break;
			case 4:
				system("CLS");
				goto main_start_no_reset;
			default:
				cout << "Csak 1,2,3 vagy 4!" << endl;
				Sleep(2000);
				system("CLS");
				break;
		}
	}

	color(120);
	bool game_over=false, game_win = false, firstPress = true;
	COORD bombTile[bCount];
	vector<COORD> flagTiles;
	int curTime = 0;
	setConsoleSize((WIDTH*3)*8+40, (HEIGHT+3)*16+40);
	srand(time(NULL));
	for(int i = 0; i < bCount; i++){
newPos:
		int bombTileX = rand() % WIDTH;
		int bombTileY = rand() % HEIGHT;
		for(int k = 0, size = (sizeof(bombTile) / sizeof(bombTile[0])); k < size; k++){ 
			if(bombTile[k].X == bombTileX && bombTile[k].Y == bombTileY) goto newPos; 
		}
		bombTile[i].X = bombTileX; bombTile[i].Y = bombTileY;
	}

	//game
	COORD cursorPos;
	cursorPos.X = WIDTH*3/2+1;
	cursorPos.Y = HEIGHT/2-1;
	bool draw = true;
	vector<COORD> usedTiles; 

	//time
	struct timespec start, finish;
	int tmpTime = 0;
	clock_gettime(CLOCK_MONOTONIC, &start); 

	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

	while(!game_over && !game_win){
		if(WIDTH*HEIGHT-bCount == usedTiles.size()) {
			game_win = true;
			continue;
		}
		if(draw) {
			SetConsoleCursorPosition(h, {0, 0});
			board(bombTile, HEIGHT, WIDTH, bCount, usedTiles, flagTiles, false, curTime);
			draw=false;
		}
		if(cursorPos.X < 1) cursorPos.X = 1;
		else if(cursorPos.X > WIDTH*3-2) cursorPos.X = WIDTH*3-2;
		else if(cursorPos.Y < 0) cursorPos.Y = 0;
		else if(cursorPos.Y > HEIGHT-1) cursorPos.Y = HEIGHT-1;
		SetConsoleCursorPosition(h, cursorPos);

key: 
		if(tmpTime == curTime){
			set_cursor(false);
			short y = HEIGHT-1;
			SetConsoleCursorPosition(h, {0,y});
			board(bombTile, HEIGHT, WIDTH, bCount, usedTiles, flagTiles, true, curTime);
			SetConsoleCursorPosition(h, cursorPos);
			tmpTime++;
		} 
		clock_gettime(CLOCK_MONOTONIC, &finish); 
		curTime = finish.tv_sec - start.tv_sec; 
		
		set_cursor(true);
		if(kbhit()){
			short cursorPos_X = cursorPos.X/3;
			switch(getch()){
				case 72: cursorPos.Y -= 1; break; //up
				case 80: cursorPos.Y += 1; break; //down
				case 77: cursorPos.X += 3; break; //right
				case 75: cursorPos.X -= 3; break; //left
				case 'b': {
					bool newPos = true;
					for(int k = 0, size = flagTiles.size(); k < size; k++){
						if(flagTiles[k].X == cursorPos_X && flagTiles[k].Y == cursorPos.Y){
							newPos = false; 
							flagTiles.erase(flagTiles.begin() + k); 
							break;
						}
					}
					if(flagTiles.size() < bCount){
						if(newPos){
							flagTiles.push_back({cursorPos_X, cursorPos.Y});
						}
						for(int i = 0, size = usedTiles.size(); i < size; i++){
							for(int j = 0, size2 = flagTiles.size(); j < size2; j++){
								if((flagTiles[j].X == usedTiles[i].X && flagTiles[j].Y == usedTiles[i].Y) && (flagTiles[j].X == cursorPos_X && flagTiles[j].Y == cursorPos.Y)) flagTiles.pop_back(); 
								goto a;
							}
						}
					} 
a:
					draw = true;
					break;
				}
				case 13: //enter
					if(!firstPress){ 
						for(int i = 0; i < bCount; i++){
							if(bombTile[i].Y == cursorPos.Y && bombTile[i].X == cursorPos.X/3){
								game_over = true;
								break;
							}
						}
					}
					else{
						for(int j = 0; j < bCount; j++){
							if(bombTile[j].X == cursorPos_X && bombTile[j].Y == cursorPos.Y){
								for(int i = 0; i < bCount; i++){
newPos2: 
									int bombTileX = rand() % WIDTH; 
									int bombTileY = rand() % HEIGHT; 
									for(int k = 0; k < bCount; k++){
										if(bombTile[k].X == bombTileX && bombTile[k].Y == bombTileY) goto newPos2;
									}
									bombTile[i].X = bombTileX; bombTile[i].Y = bombTileY;
								}
							}
						}
					}
					if(!game_over){
						firstPress = false;
						draw = uncover(cursorPos_X, cursorPos.Y, &flagTiles, &usedTiles, bombTile, bCount, HEIGHT, WIDTH);
					}
				break;
			}
		}
		else goto key;
		set_cursor(false);
	}
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), {0, 0});

	if(game_over) board(bombTile, HEIGHT, WIDTH, bCount, usedTiles, flagTiles, false, curTime, true);
	else board(bombTile, HEIGHT, WIDTH, bCount, usedTiles, flagTiles, false, curTime, false);

	short y = HEIGHT+1;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), {0, y});
	color(112);

	if(game_over) cout << "Vesztettel!";
	else if(game_win) cout << "Nyertel Gratula!";
	cout << "\nUjra kezded? (y/n): ";
	for(;;) {
		char restart = getch();
		if(restart == 'y') goto main_start;
		if(restart == 'n') break;
	}
}