#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    vector<int> sprime{2, 3, 5, 7, 23, 37, 53, 73, 373};
    
    int l, r;
    cin >> l >> r;
    auto it1 = lower_bound(sprime.begin(), sprime.end(), l);
    auto it2 = upper_bound(sprime.begin(), sprime.end(), r);

    cout << it2 - it1 << '\n';

}