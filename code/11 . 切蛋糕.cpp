#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long



signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, m;
    cin >> n >> m;
    vector<vector<int>> dp(n+2, vector<int>(m+2));
    vector<vector<int>> a(n+2, vector<int>(m+2));

    int tot = 0;
    for(int i=1; i<=n; i++){
        for(int j=1; j<=m; j++){
            cin >> a[i][j];
            tot += a[i][j];
        }
    }

    for(int i=1; i<=n; i++) tot += a[i][1] + a[i][m];
    for(int i=1; i<=m; i++) tot += a[1][i] + a[n][i];
    dp[0][0] = tot;

    vector<int> x{0}, y{0};
    
    for(int i=1; i<=n-1; i++){
        int val = 0;
        for(int j=1; j<=m; j++){
            val += a[i][j] + a[i+1][j];
        }
        x.push_back(val);
    }

    for(int j=1; j<=m-1; j++){
        int val = 0;
        for(int i=1; i<=n; i++){
            val += a[i][j] + a[i][j+1];
        }
        y.push_back(val);
    }
    
    sort(x.begin()+1, x.end(), greater<>());
    sort(y.begin()+1, y.end(), greater<>());

    for(int i=0; i<=n-1; i++){
        for(int j=0; j<=m-1; j++){
            if(i+1 <= n-1) dp[i+1][j] = dp[i][j] + x[i+1];
            if(j+1 <= m-1) dp[i][j+1] = dp[i][j] + y[j+1];
        }
    }

    vector<int> ans(n*m+2, -1);

    for(int i=0; i<=n-1; i++){
        for(int j=0; j<=m-1; j++){
            int p = (i+1)*(j+1);
            ans[p] = max(ans[p], dp[i][j]);
        }
    }

    for(int i=1; i<=n*m; i++) cout << ans[i] << ' ';
    cout << '\n';

}