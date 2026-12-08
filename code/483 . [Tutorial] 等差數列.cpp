#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, q;
    cin >> n >> q;
    vector<int> d1(n+2), d2(n+2);

    while(q--){
        int l, r, x, d;
        cin >> l >> r >> x >> d;
        d1[l] += x; 
        d1[r+1] -= x;
        d1[r+1] -= (r-l)*d;//

        d2[l+1] += d; 
        d2[r+1] -= d;
    }

    for(int i=1; i<=n; i++){
        d2[i] += d2[i-1];
        d1[i] += d2[i];
        d1[i] += d1[i-1];
        cout << d1[i] << ' ';
    }

    cout << '\n';

}