#include <bits/stdc++.h>
using namespace std;

int get(int v, int M){
    if(v>2*M){
        return (v%2==0)? v/2:-1;
    }
    return v-M;
}

bool Permutation(const vector<int> &A, vector<int> &P){
    int N=A.size();
    vector<int> vis(N+2, 0);
    int M= 0;
    int s=1;
    
    for(int i= 0; i<N; i++){
        while(vis[s]) s++;
        
        P[i] = get(A[i]-s, M);
        if(P[i]<1 || P[i]>N || vis[P[i]]) return false;
        
        vis[P[i]] = 1;
        M= max(M, P[i]);
    }
    return true;
}

void print(const vector<int> &P){
    for(int x:P){
        cout<<x<<" ";
    }
    cout<<endl;
}



int main() {
	// your code goes here
	
	int T;
	cin>>T;
	while(T--){
	    int N;
	    cin>>N;
	    vector<int> A(N), P(N);
	    for(int i = 0; i<N; i++){
	        cin>>A[i];
	    }
	    if(Permutation(A,P)) print(P);
	    else cout<< -1 <<endl;
	}
	
	return 0;

}
