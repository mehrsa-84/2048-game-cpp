#include <iostream>
#include <windows.h>
using namespace std;
HWND console = GetConsoleWindow();
  RECT ConsoleRect;
  GetWindowRect(console, &ConsoleRect); 

   MoveWindow(console, ConsoleRect.left, ConsoleRect.top, 150, 60, TRUE);
int main(){
	cout << "hello";
}