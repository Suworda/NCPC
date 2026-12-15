#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

const ll INF = 4e18;

struct DSU{
    int n, cnt;
    vector<int> fa, sz, t;

    DSU(int _n): n(_n), cnt(n), fa(n+1), sz(n+1, 1), t(n+1, INF){
        iota(fa.begin(), fa.end(), 0);
        sz[0] = 0;
    }

    int find_p(int x){
        if(fa[x] == x) return x;
        return find_p(fa[x]);
    }

    bool merge(int a, int b, int id){
        a = find_p(a);
        b = find_p(b);

        if(a == b) return false;

        if(sz[a] < sz[b]) swap(a, b);

        cnt--;
        sz[a] += sz[b];
        t[b] = id;

        fa[b] = a;
        return true;
    }

    bool same(int a, int b){
        return find_p(a) == find_p(b);
    }

    int get_ans(int a, int b, int id){
        if(!same(a, b)) return -1;

        int ans = 0;

        while(a != b){
            if(t[a] < t[b]){
                ans = t[a];
                a = fa[a];
            }
            else{
                ans = t[b];
                b = fa[b];
            }
        }

        return (ans < id ? ans : -1);
    }
};

struct Query{
    int u, v, id;
};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, q;
    cin >> n >> q;

    DSU dsu(n);

    for(int i=1; i<=q; i++){
        int ty, u, v;
        cin >> ty >> u >> v;
        if(ty == 1){
            dsu.merge(u, v, i);
        }
        else{
            cout << dsu.get_ans(u, v, i) << '\n';
        }
    }
}