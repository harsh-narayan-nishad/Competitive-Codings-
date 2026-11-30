#include<bits/stdc++.h>
using namespace std;


void printPattern(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            cout << "* ";
        }
        cout << endl;
    }
}


int main(){
    
    
    printPattern(5);
    return 0; 

}