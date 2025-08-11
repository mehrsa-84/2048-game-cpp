#include <iostream>
#include<fstream>
using namespace std;
int main(){
	string A[80];
	for(int i = 0 ; i < 80 ; i++){
		A[i] = "0";
	}
	ofstream MyFile("SaveArray.txt");
	for( int i=0;i<80;i++){
		
		MyFile<< A[i] << endl;
	}
	MyFile.close();
	return 0;
	
}