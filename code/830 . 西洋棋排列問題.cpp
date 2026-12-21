#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

const int MOD = 1e9 + 7;

struct Matrix{
    int n, m;
    vector<vector<int>> a;

    Matrix(int _n, int _m): n(_n), m(_m), a(n, vector<int>(m)){}

    Matrix operator* (const Matrix &B) const{
        assert(m == B.n);

        Matrix C(n, B.m);

        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                for(int k=0; k<B.m; k++){
                    C.a[i][k] += a[i][j] * B.a[j][k];
                    C.a[i][k] %= MOD;
                }
            }
        }
        
        return C;
    }

    Matrix qpow(ll b){
        assert(n == m);

        if(b == 0){
            Matrix I(n, n);
            for(int i=0; i<n; i++) I.a[i][i] = 1;
            return I;
        }

        Matrix x = qpow(b/2);

        if(b & 1) return x * x * (*this);
        return x * x;
    }

    vector<int> trans(vector<int> dp){
        vector<int> nxt(n);

        nxt[0] = 2*dp[1] + 4*dp[0];
        nxt[1] = dp[0] + dp[2] + 4*dp[1];
        nxt[2] = 2*dp[1] + 4*dp[2];

        return nxt;
    }

    void build(){
        for(int i=0; i<n; i++){
            vector<int> dp(n);
            dp[i] = 1;

            a[i] = trans(dp);
        }
    }
};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;

    Matrix S(1,3), A(3, 3);
    S.a[0][0] = 1;
    A.build();

    Matrix ans = S * A.qpow(n);

    cout << ans.a[0][0] << '\n';
}