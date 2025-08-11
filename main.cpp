#include <iostream>
#include <fstream>
#include <ctime>
#include <conio.h>
#include <windows.h>
using namespace std;
int myrand(int n , int m);
int mytonu(string A);
int moveleft(int A[4][4]);
int moveright( int A[4][4]);
int moveup( int A[4][4]);
int movedown( int A[4][4]);
int move(int *ptr , int VoH , bool PoN);
int merge( int *ptr , int VoH , bool PoN);
int print(int A[4][4]);
int add(int p , int A[4][4] , int i , int j , char way , int f);
int prob();
bool IsGameOver(int A[4][4]);
bool IsRightPsbl(int A[4][4]);
bool IsLeftPsbl(int A[4][4]);
bool IsUpPsbl(int A[4][4]);
bool IsDownPsbl(int A[4][4]);
char key();
int game( int A[4][4] );
int start();
int graphic(int a);
int MAX = 0, SCORE = 0 , BEST = 0;
class Save{
	private:
		int SAVESCORE[5];
		int SAVEARRAY[5][4][4];
	public:
		Save(){
			string a;
    		ifstream SaveArrayFile("SaveArray.txt");
			for (int i=0 ; getline (SaveArrayFile, a) ; i++) *(&SAVEARRAY[0][0][0] + i) = mytonu(a);
			SaveArrayFile.close();
			
			ifstream SaveScoreFile("SaveScore.txt");
			for (int i=0 ; getline (SaveScoreFile, a) ; i++) SAVESCORE[i] = mytonu(a);
			SaveScoreFile.close();
			
			ifstream SaveBestFile("SaveBest.txt");
			getline (SaveBestFile, a); BEST = mytonu(a);
			SaveBestFile.close();
		}
		int Enter(int A[4][4]);
		int last(int A[4][4]);
		int IsReached(bool A[5]);
		int Extract(int A[4][4] , int page);
};

COORD coord = { 0 , 0 } ; 
void gotoxy(int x, int y) 
{
coord.X=x;
coord.Y=y;
SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),coord);
} 

Save S;

int main(){
	
	start();
	
	system("cls");
	
	return 0;
	
}

int start(){
	system("cls");
	graphic(8);
	gotoxy(30 , 15);
	cout << " _________________________________ " << endl ;
	gotoxy(30 , 16);
	cout << "|                                 |" << endl ;
	gotoxy(30 , 17);
	cout << "|  START GAME (press 'S' or 's')  |" << endl ;
	gotoxy(30 , 18);
	cout << "|_________________________________|" << endl ;
	
	graphic(4);
	gotoxy(30 , 19);
	cout << " _________________________________ " << endl ;
	gotoxy(30 , 20);
	cout << "|                                 |" << endl ;
	gotoxy(30 , 21);
	cout << "|   CONTINUE (press 'C' or 'c')   |" << endl ;
	gotoxy(30 , 22);
	cout << "|_________________________________|" << endl ;
	
	graphic(12);
	gotoxy(30 , 23);
	cout << " _________________________________ " << endl ;
	gotoxy(30 , 24);
	cout << "|                                 |" << endl ;
	gotoxy(30 , 25);
	cout << "|      EXIT (press 'E' or 'e')    |" << endl ;
	gotoxy(30 , 26);
	cout << "|_________________________________|" << endl ;
	
	graphic(0);
	
	while(true){
	
		char m;
		m = key();
		switch(m){
			case 'S' :
				int A[4][4];
				for(int i = 0 ; i < 4 ; i++)
					for(int j = 0 ; j < 4 ; j++)
						A[i][j] = 0;		
				add(myrand(0 , 3) , A , 4 , 4 , '0' , 101);
				MAX = 0;
				SCORE = 0;
				print(A);
				game(A);
				S.last(A);
				return 0;
			case 'C' :
				system("cls");
				bool B[5];
				S.IsReached(B);
				cout << endl;
				
				if(B[1]){
					graphic(7);
					gotoxy(30,5);
					cout << " _________________________________ " << endl;
					gotoxy(30,6);
					cout << "|                                 |" << endl;
					gotoxy(30,7);
					cout << "|     128   (press 1 to play)     |" << endl;
					gotoxy(30,8);
					cout << "|_________________________________|" << endl;
					graphic(0);
					}
				else{
					gotoxy(30,5);
					cout << " _________________________________ " << endl;
					gotoxy(30,6);
					cout << "|                                 |" << endl;
					gotoxy(30,7);
					cout << "|     128   (not reached yet)     |" << endl;
					gotoxy(30,8);
					cout << "|_________________________________|" << endl;
				}
				if(B[2]){
					graphic(8);
					gotoxy(30,10);
					cout << " _________________________________ " << endl;
					gotoxy(30,11);
					cout << "|                                 |" << endl;
					gotoxy(30,12);
					cout << "|     256   (press 2 to play)     |" << endl;
					gotoxy(30,13);
					cout << "|_________________________________|" << endl;
					graphic(0);
					}
				else{
					gotoxy(30,10);
					cout << " _________________________________ " << endl;
					gotoxy(30,11);
					cout << "|                                 |" << endl;
					gotoxy(30,12);
					cout << "|     256   (not reached yet)     |" << endl;
					gotoxy(30,13);
					cout << "|_________________________________|" << endl;
				}
				if(B[3]){
					graphic(9);
					gotoxy(30,15);
					cout << " _________________________________ " << endl;
					gotoxy(30,16);
					cout << "|                                 |" << endl;
					gotoxy(30,17);
					cout << "|     512   (press 3 to play)     |" << endl;
					gotoxy(30,18);
					cout << "|_________________________________|" << endl;
					graphic(0);
					}
				else{
					gotoxy(30,15);
					cout << " _________________________________ " << endl;
					gotoxy(30,16);
					cout << "|                                 |" << endl;
					gotoxy(30,17);
					cout << "|     512   (not reached yet)     |" << endl;
					gotoxy(30,18);
					cout << "|_________________________________|" << endl;
				}
				if(B[4]){
					graphic(10);
					gotoxy(30,20);
					cout << " _________________________________ " << endl;
					gotoxy(30,21);
					cout << "|                                 |" << endl;
					gotoxy(30,22);
					cout << "|     1024  (press 4 to play)     |" << endl;
					gotoxy(30,23);
					cout << "|_________________________________|" << endl;
					graphic(0);
					}
				else{
					gotoxy(30,20);
					cout << " _________________________________ " << endl;
					gotoxy(30,21);
					cout << "|                                 |" << endl;
					gotoxy(30,22);
					cout << "|     1024  (not reached yet)     |" << endl;
					gotoxy(30,23);
					cout << "|_________________________________|" << endl;
					}
					
				if(B[0]){
					graphic(4);
					gotoxy(30,25);
					cout << " _________________________________ " << endl;
					gotoxy(30,26);
					cout << "|                                 |" << endl;
					gotoxy(30,27);
					cout << "|   LAST GAME (press 'S' or 's')  |" << endl;
					gotoxy(30,28);
					cout << "|_________________________________|" << endl;
					graphic(0);
				}
				else{
					gotoxy(30,25);
					cout << " _________________________________ " << endl;
					gotoxy(30,26);
					cout << "|                                 |" << endl;
					gotoxy(30,27);
					cout << "|       last game not saved       |" << endl;
					gotoxy(30,28);
					cout << "|_________________________________|" << endl;
				}
				    graphic(12);
				    gotoxy(30,30);
					cout << " _________________________________ " << endl;
					gotoxy(30,31);
					cout << "|                                 |" << endl;
					gotoxy(30,32);
					cout << "|     BACK (press 'E' or 'e')     |" << endl;
					gotoxy(30,33);
					cout << "|_________________________________|" << endl;
					graphic(0);
					
				while(true){
					char m;
					m = key();
					switch(m){
						case '0':
							return 0;
						case 'E':
							return start();
						case 'S':
							if(B[0]){
								S.Extract(A , 0); 
								print(A);
								return game(A);
							}
							break;
						case '1':
							if(B[1]){
								S.Extract(A , 1);
								print(A); 
								return game(A);
							}
							break;
						case '2':
							if(B[2]){
								S.Extract(A , 2); 
								print(A);
								return game(A);
							}
							break;
						case '3':
							if(B[3]){
								S.Extract(A , 3); 
								print(A);
								return game(A);
							}
							break;
						case '4':
							if(B[4]){
								S.Extract(A , 4); 
								print(A);
								return game(A);
							}
							break;
					}
				}
			case 'E' :
				return 0;
			case '0' :
				return 0;
		}
	}
}
int game(int A[4][4] ){
	int CpMAX = MAX;
	int CpSCORE = SCORE;
	int CpA[4][4];
	
	for(int i = 0 ; i< 4 ; i++)
		for(int j = 0 ; j < 4 ; j++)
			CpA[i][j] = A[i][j];
			
	while(true){
		bool flag;
		char m;
		m = key();
		switch(m){
			case 'r' : 
				flag = IsRightPsbl(A); break;
			case 'l' : 
				flag = IsLeftPsbl(A); break;
			case 'u' : 
				flag = IsUpPsbl(A); break;
			case 'd' : 
				flag = IsDownPsbl(A); break;
			case '0' :
				return 0;
			case 'E' :
				S.last(A);
				return start();
			case 'N' : 
				for(int i = 0 ; i < 4 ; i++)
					for(int j = 0 ; j < 4 ; j++)
						A[i][j] = 0;
				MAX = 0;
				SCORE = 0;
				add(myrand(0 , 3) , A , 4 , 4 , '0' , 101);
				print(A);
				return game(A);
			case 'U' :
				MAX = CpMAX;
				SCORE = CpSCORE;
				for(int i = 0 ; i < 4 ; i++)
					for(int j = 0 ; j < 4 ; j++){
						A[i][j] = CpA[i][j];
				}
				print(A);
				break;
		}
		if('U' == m) continue;
		if(flag){
			CpMAX = MAX;
			CpSCORE = SCORE;
		for(int i = 0 ; i < 4 ; i++)
			for(int j = 0 ; j < 4 ; j++)
				CpA[i][j] = A[i][j];
			switch(m){
				case 'u': moveup(A);  break;		
				case 'd': movedown(A); break;				
				case 'r': moveright(A); break;				
				case 'l': moveleft(A); break;
			}
			print(A);
		}
		if(11 == MAX){
			system("cls");
			graphic(11);
			gotoxy(44 , 18);
			cout << "YOU WIN!";
			
			graphic(0);
			
			while(true){
				char m;
				m = key();
				switch(m){
					case '0' :
						for(int i = 0 ; i < 4 ; i ++)
							for(int j = 0 ; j < 4 ; j++)
								A[i][j] = 0;
						return 0;
					case 'E' :
						for(int i = 0 ; i < 4 ; i ++)
							for(int j = 0 ; j < 4 ; j++)
								A[i][j] = 0;
						S.last(A);
						return start();
					case 'N' :	
						for(int i = 0 ; i < 4 ; i++)
							for(int j = 0 ; j < 4 ; j++)
								A[i][j] = 0;
						MAX = 0;
						SCORE = 0;
						add(myrand(0 , 3) , A , 4 , 4 , '0' , 101);
						print(A);
						return game(A);
					case 'U' :
						MAX = CpMAX;
						SCORE = CpSCORE;
						for(int i = 0 ; i < 4 ; i++)
							for(int j = 0 ; j < 4 ; j++){
								A[i][j] = CpA[i][j];
							}
						print(A);
						break;
				}
				if('U' == m) break;
			}
		}
		if(IsGameOver(A)){
			system("cls");
			graphic(12);
			gotoxy(44 , 18); 
			cout << "GAME OVER!";
			graphic(0);
			char m;
			while(true){
				m = key();
				switch(m){
					case '0':
						for(int i = 0 ; i < 4 ; i ++)
							for(int j = 0 ; j < 4 ; j++)
								A[i][j] = 0;
						return 0;
					case 'E':
						for(int i = 0 ; i < 4 ; i ++)
							for(int j = 0 ; j < 4 ; j++)
								A[i][j] = 0;
						S.last(A);
						return start();
					case 'N':
						for(int i = 0 ; i < 4 ; i++)
							for(int j = 0 ; j < 4 ; j++)
								A[i][j] = 0;
						MAX = 0;
						SCORE = 0;
						add(myrand(0 , 3) , A , 4 , 4 , '0' , 101);
						print(A);
						return game(A);
					case 'U':
						MAX = CpMAX;
						SCORE = CpSCORE;
						for(int i = 0 ; i < 4 ; i++)
							for(int j = 0 ; j < 4 ; j++){
								A[i][j] = CpA[i][j];
							}
						print(A);
						break;
				}
				if('U' == m) break;
			}
		}
		
	}
	return 0;
}
bool IsGameOver(int A[4][4]){
	for(int i = 0 ; i < 4 ; i++)
	    for(int j = 0 ; j < 4 ; j++ )
	        if (A[i][j] == 0) return 0;
	
	for(int i = 0 ; i < 4 ; i++)
		for(int j = 0 ; j < 4 ; j++){
			if(i < 3 && j < 3)
				if(A[i][j] == A[i + 1][j] || A[i][j] == A[i][j + 1]) return 0;
			if(i == 3 && j < 3)
				if(A[i][j] == A[i][j + 1]) return 0;
			if(j == 3 && i < 3)
				if(A[i][j] == A[i + 1][j]) return 0;
		}
	
	return 1;	
}
int prob(){
	int p;
	p = myrand(1 , 20);
	if(p <= 3) return 2;
	return 1;
}
char key(){
	while(true){
		int n = 0;
		bool flag = false;	
		while(true){
			char ch;
			ch = getch();
			n += (int)ch;
			if(n < 0) flag = true;
			if(n > 0)
				break;
		}
		if(flag)
			switch(n){
				case 40 : return 'u';
				case 48 : return 'd';
				case 45 : return 'r';
				case 43 : return 'l';
				case 51 : return '0';
			}
		else
			switch(n){
				case 117 : return 'U';
				case  85 : return 'U';
				case  78 : return 'N';
				case 110 : return 'N';
				case  27 : return '0';
				case   8 : return 'E';
				case 101 : return 'E';
				case  69 : return 'E';
				case  13 : return 'S';
				case 115 : return 'S';
				case  83 : return 'S';
				case  49 : return '1';
				case  50 : return '2';
				case  51 : return '3';
				case  52 : return '4';
				case  99 : return 'C';
				case  67 : return 'C';
			}
	}
}
int print(int A[4][4]){
	system("cls");
	graphic(8);
	gotoxy(32 , 7 );
	cout << "NEW  (press 'N' or 'n')" ;
	graphic(4);
	gotoxy(32 , 8);
	cout << "UNDO (press 'U' or 'u')" ;
	graphic(12);
	gotoxy(32 , 9);
	cout << "EXIT (press 'E' or 'e')" ; 
	
	graphic(11);
	gotoxy(32 , 10);
	if(BEST >= 1000){
		int temp;
		temp = BEST / 100;
		if(temp < 100){
		if(temp % 10 == 0)
		cout << "BEST: " << temp / 10.0 << "K" << "        ";
		else
		cout << "BEST: " << temp / 10.0 << "K" << "      "  ;
		}
		else if(temp < 1000){
		if(temp % 10 == 0)
		cout << "BEST: " << temp / 10.0 << "K" << "       " ;	
		else
		cout << "BEST: " << temp / 10.0 << "K" << "     "   ;
		}
	}
	else{
		if(BEST < 10)
			cout << "BEST: " << BEST << "         ";
		else if(BEST < 100)
			cout << "BEST: " << BEST << "        " ;
		else
			cout << "BEST: " << BEST << "       "  ;
	}
	graphic(10);
	if(SCORE >= 1000){
		int temp;
		temp = SCORE / 100;
		cout << "SCORE: " << temp / 10.0 << "K" << endl;
	}
	else cout << "SCORE: " << SCORE << endl;
	
	graphic(0);
	
	string CpA[4][4];
	for(int i = 0 ; i < 4 ; i++)
		for(int j = 0 ; j < 4 ; j++){
			switch(A[i][j]){
				case 0 : CpA[i][j] = "      "; break;
				case 1 : CpA[i][j] = "   2  "; break;
				case 2 : CpA[i][j] = "   4  "; break;
				case 3 : CpA[i][j] = "   8  "; break;
				case 4 : CpA[i][j] = "  16  "; break;
				case 5 : CpA[i][j] = "  32  "; break;
				case 6 : CpA[i][j] = "  64  "; break;
				case 7 : CpA[i][j] = "  128 "; break;
				case 8 : CpA[i][j] = "  256 "; break;
				case 9 : CpA[i][j] = "  512 "; break;
				case 10: CpA[i][j] = " 1024 "; break;
				case 11: CpA[i][j] = " 2048 "; break;
			}
		}
	for(int i = 0 ; i < 4 ; i++){
		
		gotoxy(32 , 15 + i * 4);
		graphic(A[i][0]);
		cout << " ______  ";
		graphic(A[i][1]);
		cout << "______  ";
		graphic(A[i][2]);
		cout << "______  ";
		graphic(A[i][3]);
		cout << "______ " ;
		
		gotoxy(32 , 16 + i * 4);
		graphic(A[i][0]);
		cout << "|      |";
		graphic(A[i][1]);
		cout << "|      |";
		graphic(A[i][2]);
		cout << "|      |";
		graphic(A[i][3]);
		cout << "|      |";
		
		gotoxy(32 , 17 + i * 4);
		graphic(A[i][0]);
		cout << "|" << CpA[i][0] << "|";
		graphic(A[i][1]);
		cout << "|" << CpA[i][1] << "|";
		graphic(A[i][2]);
		cout << "|" << CpA[i][2] << "|";
		graphic(A[i][3]);
		cout << "|" << CpA[i][3] << "|";
		
		gotoxy(32 , 18 + i * 4);
		graphic(A[i][0]);
		cout << "|______|";
		graphic(A[i][1]);
		cout << "|______|";
		graphic(A[i][2]);
		cout << "|______|";
		graphic(A[i][3]);
		cout << "|______|";
	}
	
	graphic(0);
	
	return 0;
}
int merge( int *ptr , int VoH , bool PoN){
	if(PoN){
		for(int i = 0 ; i < 3 ; i++)
			if(*(ptr + i * VoH) == *(ptr + (i + 1) * VoH) && *(ptr + i * VoH)){
				*(ptr + i * VoH) += 1;
				switch(*(ptr + i * VoH)){
					case  1 : SCORE +=   2 ; break;
					case  2 : SCORE +=   4 ; break;
					case  3 : SCORE +=   8 ; break;
					case  4 : SCORE +=  16 ; break;
					case  5 : SCORE +=  32 ; break;
					case  7 : SCORE +=  128; break;
					case  8 : SCORE +=  256; break;
					case  9 : SCORE +=  512; break;
					case 10 : SCORE += 1024; break;
					case 11 : SCORE += 2048; break;
				}
				if(SCORE > BEST) BEST = SCORE;
				if(MAX < *(ptr + i * VoH)) MAX =  *(ptr + i * VoH);
				*(ptr + (i + 1) * VoH) = 0;
			}
		move(ptr , VoH , PoN);
		return 0;
	}
	for(int i = 3 ; i >= 1 ; i--)
		if(*(ptr + i * VoH) == *(ptr + (i - 1) * VoH) && *(ptr + i * VoH)){
			*(ptr + i * VoH) += 1;
			switch(*(ptr + i * VoH)){
				case  1 : SCORE +=   2 ; break;
				case  2 : SCORE +=   4 ; break;
				case  3 : SCORE +=   8 ; break;
				case  4 : SCORE +=  16 ; break;
				case  5 : SCORE +=  32 ; break;
				case  7 : SCORE +=  128; break;
				case  8 : SCORE +=  256; break;
				case  9 : SCORE +=  512; break;
				case 10 : SCORE += 1024; break;
				case 11 : SCORE += 2048; break;
			}
			if(SCORE > BEST) BEST = SCORE;
			if(MAX < *(ptr + i * VoH)) MAX = *(ptr + i * VoH);
			*(ptr + (i - 1) * VoH) = 0;
		}
		move(ptr , VoH , PoN);
	return 0;
}
int move(int *ptr , int VoH , bool PoN){
	if(PoN){
		for(int i = 0 ; i < 3 ; i++){
			if(0 == *(ptr + i * VoH))
				for(int j = i + 1; j < 4 ; j++)
					if(0 != *(ptr + j * VoH)){
						*(ptr + i * VoH) = *(ptr + j * VoH);
						*(ptr + j * VoH) = 0;
						break;
					}
		}
		return 0;
	}
	for(int i = 3 ; i >= 1 ; i--){
		if(0 == *(ptr + i * VoH))
			for(int j = i - 1 ; j>= 0 ; j--)
				if(0 != *(ptr + j * VoH)){
					*(ptr + i * VoH) = *(ptr + j * VoH);
					*(ptr + j * VoH) = 0;
					break;
				}
	}
	return 0;
}
int moveleft( int A[4][4]){
	    
	for(int i = 0 ; i < 4 ; i++)
		move(&A[i][0] , 1 , 1);
	
	int CpMAX = MAX;
		
	for(int i = 0 ; i < 4 ; i++)
		merge( &A[i][0] , 1 , 1);
		
	if(MAX - CpMAX == 1) S.Enter(A);
	
	for(int i = 1 ; i < 3 ; i++)
		for(int j = 0 ; j < 4 ; j++)
			if(0 == A[i][j]){
				add(prob() , A , i , j , 'r' , myrand(1 , 100));
				return 0;
			}
	for(int j = 0 ; j < 4 ; j++)
		if(0 == A[0][j]){
			add(prob() , A , 0 , j , 'r' , myrand(1 , 100));
			return 0;
		}
	for(int j = 0 ; j < 4 ; j++)
		if(0 == A[3][j]){
			add(prob() , A , 3 , j , 'r' , myrand(1 , 100));
			return 0;
		}
	return 0;
}
int moveright( int A[4][4]){
	    
	for(int i = 0 ; i < 4 ; i++)
		move(&A[i][0] , 1 , 0);
	
	int CpMAX = MAX;	
	for(int i = 0 ; i < 4 ; i++)
		merge( &A[i][0] , 1 , 0);
	if(MAX - CpMAX == 1) S.Enter(A);
	
	for(int i = 2 ; i >= 1 ; i--)
		for(int j = 3 ; j >= 0 ; j--)
			if(0 == A[i][j]){
				add(prob() , A , i , j , 'l' , myrand(1 , 100));
				return 0;
			}
	for(int j = 3 ; j >= 0 ; j--)
		if(0 == A[3][j]){
			add(prob() , A , 3 , j , 'l' , myrand(1 , 100));
			return 0;
		}
	for(int j = 3 ; j >= 0 ; j--)
		if(0 == A[0][j]){
			add(prob() , A , 0 , j , 'l' , myrand(1 , 100));
			return 0;
		}
	
	return 0;
}
int moveup( int A[4][4]){
	for(int j = 0 ; j < 4 ; j++)
		move(&A[0][j] , 4 , 1);
		
	int CpMAX = MAX;
	for(int j = 0 ; j < 4 ; j++)
		merge( &A[0][j] , 4 , 1);
	if(MAX - CpMAX == 1) S.Enter(A);
	
	for(int j = 1 ; j < 3 ; j++)
		for(int i = 0 ; i < 4 ; i++)
			if(0 == A[i][j]){
				add(prob() , A , i , j , 'd' , myrand(1 , 100));
				return 0;
			}
	for(int i = 0 ; i < 4 ; i++)
		if(0 == A[i][0]){
			add(prob() , A , i , 0 , 'd' , myrand(1 , 100));
			return 0;
		}
	for(int i = 0 ; i < 4 ; i++)
		if(0 == A[i][3]){
			add(prob() , A , i , 3 , 'd' , myrand(1 , 100));
			return 0;
		}
	return 0;
}
int movedown( int A[4][4]){
	for(int j = 0 ; j < 4 ; j++)
		move(&A[0][j] , 4 , 0);
	
	int CpMAX = MAX;
	for(int j = 0 ; j < 4 ; j++)
		merge( &A[0][j] , 4 , 0);
	if(MAX - CpMAX == 1) S.Enter(A);
	
	for(int j = 2 ; j >= 1 ; j--)
		for(int i = 3 ; i >= 0 ; i--)
			if(0 == A[i][j]){
				add(prob() , A , i , j , 'u' , myrand(1 , 100));
				return 0;
			}
	for(int i = 3 ; i >= 0 ; i--)
		if(0 == A[i][3]){
			add(prob() , A , i , 3 , 'u' , myrand(1 , 100));
			return 0;
		}
	for(int i = 3 ; i >= 0 ; i--)
		if(0 == A[i][0]){
			add(prob() , A , i , 0 , 'u' , myrand(1 , 100));
			return 0;
		}
	return 0;
}
int myrand(int n , int m){
	if(n == m) return n;
	
	string a;
	string A[100];
    ifstream MyReadFile("random sorce.txt");
	for (int i=0; getline (MyReadFile, a) ; i++) A[i] = a;
	MyReadFile.close();
	
	int t = time(0) % 100;
	
	return mytonu(A[t]) % (m - n + 1) + n;
}
int mytonu(string A){
	int a = 0;
	for(int i = 0 ; A[i] != '\0' ; i++){
		a *= 10;
		a += A[i] - 48;
	}
	return a;
}
int add(int p , int A[4][4] , int i , int j , char way , int f){
	if(101 == f){
		int t1;
		t1 = myrand(0 , 15);
		i = t1 / 4;
		j = t1 % 4;
		switch(p){
			case 0 : A[i][j] = 1; break;
			case 1 : A[i][j] = 1; break;
			default : A[i][j] = 2; break;
		}
		int t2;
		t2 = myrand(0 , 14);
		if(15 != t1 && t1 == t2) t2 = 15;
		i = t2 / 4;
		j = t2 % 4;
		switch(p){
			case 0: A[i][j] = 1; break;
			case 2: A[i][j] = 1; break;
			default : A[i][j] = 2; break;
		}
		if(0 == p)
			MAX = 1;
		else
			MAX = 2;
		
		return 0;
	}
	if(0 == f){
		A[i][j] = p;
		return 0;
	}
	switch(way){
		case 'u':
			if(j > 0 && 0 == A[i][j - 1] ) return add(p , A , i , j - 1 , 'l' , f - 1); 
			if(i > 0 && 0 == A[i - 1][j] ) return add(p , A , i - 1 , j , 'u' , f - 1);
			if(j < 3 && 0 == A[i][j + 1] ) return add(p , A , i , j + 1 , 'r' , f - 1);
			if(i < 3 && 0 == A[i + 1][j] ) return add(p , A , i + 1 , j , 'd' , f - 1);
			A[i][j] = p;
			return 0;
		case 'r':
			if(i > 0 && 0 == A[i - 1][j] ) return add(p , A , i - 1 , j , 'u' , f - 1);
			if(j < 3 && 0 == A[i][j + 1] ) return add(p , A , i , j + 1 , 'r' , f - 1);
			if(i < 3 && 0 == A[i + 1][j] ) return add(p , A , i + 1 , j , 'd' , f - 1);
			if(j > 0 && 0 == A[i][j - 1] ) return add(p , A , i , j - 1 , 'l' , f - 1);
			A[i][j] = p;
			return 0;
		case 'd':
			if(j < 3 && 0 == A[i][j + 1] ) return add(p , A , i , j + 1 , 'r' , f - 1);
			if(i < 3 && 0 == A[i + 1][j] ) return add(p , A , i + 1 , j , 'd' , f - 1);
			if(j > 0 && 0 == A[i][j - 1] ) return add(p , A , i , j - 1 , 'l' , f - 1);
			if(i > 0 && 0 == A[i - 1][j] ) return add(p , A , i - 1 , j , 'u' , f - 1);
			A[i][j] = p;
			return 0;
		case 'l':
			if(i < 3 && 0 == A[i + 1][j] ) return add(p , A , i + 1 , j , 'd' , f - 1);
			if(j > 0 && 0 == A[i][j - 1] ) return add(p , A , i , j - 1 , 'l' , f - 1);
			if(i > 0 && 0 == A[i - 1][j] ) return add(p , A , i - 1 , j , 'u' , f - 1);
			if(j < 3 && 0 == A[i][j + 1] ) return add(p , A , i , j + 1 , 'r' , f - 1);
			A[i][j] = p;
			return 0;
	}
	return 0;
}

bool IsRightPsbl(int A[4][4]){
	for(int i = 0 ; i < 4 ; i++)
		for(int j = 0 ; j < 3 ; j++)
			if(A[i][j] != 0 && A[i][j + 1] == 0) return 1;
	for(int i = 0 ; i < 4 ; i++)
		for(int j = 0 ; j < 3 ; j++)
			if(A[i][j] == A[i][j + 1] && A[i][j] != 0) return 1;
	return 0;
}
bool IsLeftPsbl(int A[4][4]){
	for(int i = 0 ; i < 4 ; i++)
		for(int j = 3 ; j > 0 ; j--)
			if(A[i][j] != 0 && A[i][j - 1] == 0) return 1;
	for(int i = 0 ; i < 4 ; i++)
		for(int j = 3 ; j > 0 ; j--)
			if(A[i][j] == A[i][j - 1] && A[i][j] != 0) return 1;
	return 0;
}
bool IsUpPsbl(int A[4][4]){
	for(int j = 0 ; j < 4 ; j++)
		for(int i = 3 ; i > 0 ; i--)
			if(A[i][j] != 0 && A[i - 1][j] == 0) return 1;
	for(int j = 0 ; j < 4 ; j++)
		for(int i = 3 ; i > 0 ; i--)
			if(A[i][j] == A[i - 1][j] && A[i][j] != 0) return 1;
	return 0;
}
bool IsDownPsbl(int A[4][4]){
	for(int j = 0 ; j < 4 ; j++)
		for(int i = 0 ; i < 3 ; i++)
			if(A[i][j] != 0 && A[i + 1][j] == 0) return 1;
	for(int j = 0 ; j < 4 ; j++)
		for(int i = 0 ; i < 3 ; i++)
			if(A[i][j] == A[i + 1][j] && A[i][j] != 0) return 1;
	return 0;
}
int graphic(int a){
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	switch(a){
		case 0 :
			SetConsoleTextAttribute(h , 7);
		//white
			break;
		case 1 :
			SetConsoleTextAttribute(h , 3);
		//aqua
			break;
		case 2 :
			SetConsoleTextAttribute(h , 9);
		//light blue
			break;
		case 3 :
			SetConsoleTextAttribute(h , 11);
		//light aqua
			break;
		case 4 :
			SetConsoleTextAttribute(h , 1);
		//blue	
			break;
		case 5 :
			SetConsoleTextAttribute(h , 13);
		//light purple	
			break;
		case 6 :
			SetConsoleTextAttribute(h , 5);
		//purple	
			break;
		case 7 :
			SetConsoleTextAttribute(h , 12);
		//light red	
			break;
		case 8 :
			SetConsoleTextAttribute(h , 10);
		//light green	
			break;
		case 9 :
			SetConsoleTextAttribute(h , 2);
		//greem 	
			break;
		case 10 :
			SetConsoleTextAttribute(h , 8);
		//gray	
			break;
		case 11 :
			SetConsoleTextAttribute(h , 6);
		//yellow	
			break;
		case 12 :
			SetConsoleTextAttribute(h , 4);
		//red
			break;	
	}
	return 0;
}
int Save :: Enter(int A[4][4]){
	switch(MAX){
		case 7  :
			for(int i = 0 ; i < 4 ; i++)
				for(int j = 0 ; j < 4 ; j++)
					SAVEARRAY[1][i][j] = A[i][j];
			SAVESCORE[1] = SCORE;
			break;
		case 8  :
			for(int i = 0 ; i < 4 ; i++)
				for(int j = 0 ; j < 4 ; j++)
					SAVEARRAY[2][i][j] = A[i][j];
			SAVESCORE[2] = SCORE;
			break;
		case 9  :
			for(int i = 0 ; i < 4 ; i++)
				for(int j = 0 ; j < 4 ; j++)
					SAVEARRAY[3][i][j] = A[i][j];
			SAVESCORE[3] = SCORE;
			break;
		case 10 :
			for(int i = 0 ; i < 4 ; i++)
				for(int j = 0 ; j < 4 ; j++)
					SAVEARRAY[4][i][j] = A[i][j];
			SAVESCORE[4] = SCORE;
			break;	
	}
	return 0;
}
int Save :: last(int A[4][4]){
	for(int i = 0 ; i < 4 ; i++)
		for(int j = 0 ; j < 4 ; j++)
			SAVEARRAY[0][i][j] = A[i][j];
	ofstream SaveArrayFile("SaveArray.txt");
	for(int page = 0 ; page < 5 ; page++)
		for(int i = 0 ; i < 4 ; i++)
			for(int j = 0 ; j < 4 ; j++)
				SaveArrayFile << SAVEARRAY[page][i][j] << endl;
	SaveArrayFile.close();
			
	SAVESCORE[0] = SCORE;
	ofstream SaveScoreFile("SaveScore.txt");
	for(int page = 0 ; page < 5 ; page++)
		SaveScoreFile << SAVESCORE[page] << endl;
	SaveScoreFile.close();
			
	ofstream SaveBestFile("SaveBest.txt");
	SaveBestFile << BEST << endl;
	SaveBestFile.close();
			
	return 0;
}
int Save :: IsReached(bool A[5]){
	for(int i = 0 ; i < 5 ; i++) A[i] = false;
	for(int page = 0 ; page < 5 ; page++)
		for(int i = 0 ; i < 4 ; i++){
			if(A[page]) break;
			for(int j = 0 ; j < 4 ; j++)
				if(SAVEARRAY[page][i][j] != 0){
					A[page] = true;
					break;
				}
		}
	return 0;			
}
int Save :: Extract(int A[4][4] , int page){
	for(int i = 0 ; i < 4 ; i++)
		for(int j = 0 ; j < 4 ; j++)
			A[i][j] = SAVEARRAY[page][i][j];
	SCORE = SAVESCORE[page];
	return 0;
}