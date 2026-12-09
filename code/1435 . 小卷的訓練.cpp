#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

const int MOD = 998244353;
int fact[6000005];

void init(){
    fact[0] = 1;
    for(int i=1; i<=6000000; i++){
        fact[i] = fact[i-1] * i % MOD;
    }
}

int qpow(int a, int b, int M){
    if(b == 0) return 1%M;
    a %= M;

    int m = qpow(a, b/2, M);
    if(b & 1) return m * m % M * a % M;
    else return m * m % M; 
}

int inv(int x){
    return qpow(x, MOD-2, MOD); 
}

int C(int n, int m){
    if(n < 0 || m < 0 || n < m) return 0;

    return fact[n] * inv(fact[m]) % MOD * inv(fact[n-m]) % MOD;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    init();

    int n, d, b;
    cin >> n >> d >> b;
    
    vector<int> A(n+1), a(d+1, -1);

    for(int i=0; i<n; i++){
        cin >> A[i];
        int id = i%d + 1;
        if(a[id] == -1){
            a[id] = A[i];
        } 
        else{
            if(A[i] != -1 && a[id] != A[i]){
                cout << 0 << '\n';
                return 0;
            }
        }
    }

    int x = 0;
    int cnt = 0;
    for(int i=1; i<=d; i++){
        if(a[i] != -1){
            x += a[i];
        }
        else{
            cnt += (a[i] == -1);
        }
    }

    if(cnt == 0){
        int rst = 0;
        for(int i=1; i<=d; i++){
            rst += a[i];
        }
        if(rst == b){
            cout << 1 << '\n';
            return 0;
        }
        else{
            cout << 0 << '\n';
            return 0;
        }
    }

    d = cnt;
    b -= x;
    cout << C(b+d-1, d-1) << '\n';
}