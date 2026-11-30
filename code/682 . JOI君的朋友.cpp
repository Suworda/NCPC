#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

struct DSU{
    int n, cnt;
    vector<int> fa, sz;

    DSU(int _n): n(_n), cnt(n), fa(n+1), sz(n+1, 1){
        iota(fa.begin(), fa.end(), 0);
        sz[0] = 0;
    }

    int find_p(int u){
        if(fa[u] == u) return u;
        return fa[u] = find_p(fa[u]);
    }

    bool merge(int a, int b){
        a = find_p(a);
        b = find_p(b);

        if(a == b) return false;

        if(sz[a] < sz[b]) swap(a, b);

        fa[b] = a;
        sz[a] += sz[b];
        cnt--;

        return true;
    }

    bool same(int a, int b){
        return find_p(a) == find_p(b);
    }

    int size(int u){
        return sz[find_p(u)];
    }
};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, m;
    cin >> n >> m;

    DSU dsu(n);

    while(m--){
        int ty, x, y;
        cin >> ty;
        if(ty == 1){
            cin >> x >> y;
            dsu.merge(x, y);
        }
        else if(ty == 2){
            cin >> x >> y;
            if(dsu.same(x, y)) cout << "Yes\n";
            else cout << "No\n";
        }
        else{
            cin >> x;
            cout << dsu.size(x) << '\n';;
        }
    }

}