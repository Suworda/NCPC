#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

int LOG = 64;

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, q;
    cin >> n >> q;
    vector<vector<int>> up(LOG, vector<int>(n+1));
    for(int i=1; i<=n; i++){
        int a;
        cin >> a;
        up[0][i] = a;
    }

    for(int i=1; i<LOG; i++){
        for(int u=1; u<=n; u++){
            up[i][u] = up[i-1][up[i-1][u]];
        }
    }

    while(q--){
        int x, k;
        cin >> x >> k;
        for(int i=LOG-1; i>=0; i--){
            if((k >> i) & 1) x = up[i][x];
        }

        cout << x << '\n';
    }

}