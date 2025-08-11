#include <iostream>
#include <fstream>
using namespace std;
	
string mytostr(int n){
	string PAns = "" , Ans = "";
	int s = 0;
	while(true){
		s++;
		PAns += n % 10 + 48;
		n /= 10;
		if(0 == n) break;
	}
	for(int i = 0 ; i < s ; i++) Ans += PAns[s - i - 1];
	return Ans;
}

int main(){
	
	int A[100];
	for(int i = 0 ; i < 15 ; i++)
		A[98 - 7 * i] = (7 * i + 1);
	for(int i = 0 ; i < 14 ; i++)
		A[7 * i + 4] = (7 * i + 4) ;
	for(int i = 0 ; i < 14 ; i++)
		A[94 - 7 * i] = (7 * i + 2) ;
	for(int i = 0 ; i < 14 ; i++)
		A[7 * i + 5] = (7 * i + 3) ;
	for(int i = 0 ; i < 15 ; i++)
		A[7 * i + 1] = (7 * i) ;
	for(int i = 0 ; i < 14 ; i++)
		A[93 - 7 * i] = (7 * i + 6) ;
	for(int i = 0 ; i < 14 ; i++)
		A[7 * i + 6] = (7 * i + 5) ;	
	ofstream MyFile("random sorce.txt");
	for( int i=0;i<100;i++){
		
		MyFile<< mytostr(A[i]) << endl;
	}
	MyFile.close();
	return 0;
}