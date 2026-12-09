#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

const int D = 1e10;

void sol(){
    int n;
    cin>>n;
    int ans = 0;
    int x[n], y[n];

    for(int i=0; i<n; i++){
        cin >> x[i] >> y[i];
    }

    
    for(int i=0; i<n; i++){
        unordered_map<int, int> cnt;

        for(int j=0; j<n; j++){
            if(i == j) continue;

            int dx = x[i] - x[j];
            int dy = y[i] - y[j];

            int g = gcd(dx, dy);

            dx /= g;
            dy /= g;

            ans += cnt[-dy*D + dx] + cnt[dy*D - dx];

            cnt[dx*D + dy]++;
            
        }
    }

    cout << ans << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t;
    cin >> t;
    while(t--) sol();

}