#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct DSU{
    int n, cnt;
    vector<int> fa, sz;

    DSU(int _n): n(_n), cnt(n), fa(n+1), sz(n+1, 1){
        iota(fa.begin(), fa.end(), 0);
        sz[0] = 0;
    }

    int find_p(int x){
        if(fa[x] == x) return x;
        return fa[x] = find_p(fa[x]);
    }

    bool merge(int a, int b){
        a = find_p(a);
        b = find_p(b);

        if(a == b) return false;

        if(sz[a] < sz[b]) swap(a, b);

        cnt--;
        sz[a] += sz[b];

        fa[b] = a;
        return true;
    }

    bool same(int a, int b){
        return find_p(a) == find_p(b); 
    }
};

struct Step{
    int v, id;
};

struct Tree{
    int n, LOG;
    vector<vector<pair<int,int>>> nxt;
    vector<vector<Step>> up;
    vector<int> dep;

    Tree(int _n): n(_n), LOG(__lg(n)+1), dep(n+1), nxt(n+1), up(LOG, vector<Step>(n+1)){}

    void add_edge(int a, int b, int c){
        nxt[a].push_back({b, c});
        nxt[b].push_back({a, c});
    }

    void build(){
        vector<bool> vis(n+1);
        auto dfs = [&](auto &&dfs, int u, int p, int edge_id) -> void {
            up[0][u] = {p, edge_id};
            dep[u] = dep[p] + 1;
            vis[u] = 1;

            for(auto [v, id]: nxt[u]){
                if(v == p) continue;
                
                dfs(dfs, v, u, id);
            }
        };


        for(int i=1; i<=n; i++){
            if(vis[i]) continue;
            dfs(dfs, i, 0, 0);
        }

        for(int i=1; i<LOG; i++){
            for(int u=1; u<=n; u++){
                auto first = up[i-1][u];
                auto second = up[i-1][first.v];

                up[i][u] = {second.v, max(first.id, second.id)};
            }
        }
    }

    Step jump(int u, int k){
        Step step = {u, 0};
        for(int i=LOG-1; i>=0; i--){
            if((k >> i) & 1){
                auto [u, id] = step;
                step = {up[i][u].v, max(id, up[i][u].id)};
            }
        }

        return step;
    }

    int lca(int x, int y){
        if(dep[x] < dep[y]) swap(x, y);

        x = jump(x, dep[x] - dep[y]).v;

        if(x == y) return x;

        for(int i=LOG-1; i>=0; i--){
            if(up[i][x].v != up[i][y].v){
                x = up[i][x].v;
                y = up[i][y].v;
            }
        }

        return up[0][x].v;
    }

    int query_max(int u, int anc, int v){
        int a = jump(u, dep[u] - dep[anc]).id;
        int b = jump(v, dep[v] - dep[anc]).id;

        return max(a, b);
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
    Tree tree(n);

    vector<Query> Q;

    for(int i=1; i<=q; i++){
        int ty, u, v;
        cin >> ty >> u >> v;

        if(ty == 1){
            if(dsu.merge(u, v)){
                tree.add_edge(u, v, i);
            }
        }
        else{
            Q.push_back({u, v, i});
        }
    }

    tree.build();

    for(auto [u, v, id]: Q){
        if(!dsu.same(u, v)){
            cout << -1 << '\n';
            continue;
        }

        int anc = tree.lca(u, v);
        int ans = tree.query_max(u, anc, v);

        if(ans <= id) cout << ans << '\n';
        else cout << -1 << '\n';
    }
}