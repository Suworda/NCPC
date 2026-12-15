#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct KRT{
    int n, tot, LOG;

    vector<int> fa, sz, pa, val, dep, top;
    vector<vector<int>> up;

    KRT(int _n):
        n(_n), tot(n),
        sz(2*n+1, 1),
        fa(2*n+1),
        pa(2*n+1),
        val(2*n+1),
        dep(2*n+1),
        top(2*n+1){

        iota(fa.begin(), fa.end(), 0);
        iota(top.begin(), top.end(), 0);
        sz[0] = 0;
    }

    int find_p(int x){
        if(fa[x] == x) return x;
        return fa[x] = find_p(fa[x]);
    }

    bool same(int a, int b){
        return find_p(a) == find_p(b);
    }

    bool merge(int a, int b, int w){
        a = find_p(a);
        b = find_p(b);

        if(a == b) return false;

        int u = ++tot;
        val[u] = w;
        pa[top[a]] = pa[top[b]] = u;

        if(sz[a] < sz[b]) swap(a, b);
        sz[a] += sz[b];
        fa[b] = a;

        top[a] = u;
        return true;
    }

    void build_up(){
        LOG = __lg(n) + 1;
        up.assign(LOG, vector<int>(tot+1));

        for(int u=tot; u>=1; u--){
            if(!pa[u]) up[0][u] = u;
            else{
                up[0][u] = pa[u];
                dep[u] = dep[pa[u]] + 1;
            }
        }

        for(int i=1; i<LOG; i++){
            for(int u=1; u<=tot; u++){
                up[i][u] = up[i-1][up[i-1][u]];
            }
        }
    }

    int jump(int u, int k){
        for(int i=LOG-1; i>=0; i--){
            if((k >> i) & 1) u = up[i][u];
        }

        return u;
    }

    int lca(int x, int y){
        if(dep[x] < dep[y]) swap(x, y);

        x = jump(x, dep[x] - dep[y]);
        
        for(int i=LOG-1; i>=0; i--){
            if(up[i][x] != up[i][y]){
                x = up[i][x];
                y = up[i][y];
            }
        }
        
        if(x == y) return x;
        return up[0][x];
    }

    int query(int a, int b){
        if(!same(a, b)) return -1;
        return val[lca(a, b)];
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

    KRT krt(n);
    vector<Query> Q;

    for(int i=1; i<=q; i++){
        int ty, u, v;
        cin >> ty >> u >> v;
        if(ty == 1){
            krt.merge(u, v, i);
        }
        else{
            Q.push_back({u, v, i});
        }
    }

    krt.build_up();

    for(auto [u, v, id]: Q){
        int ans = krt.query(u, v);
        cout << (ans <= id ? ans : -1) << '\n';
    }

}