#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

struct DSU{
    int n, cnt;
    vector<int> fa, sz;

    DSU(int _n): n(_n), cnt(n), fa(n+1), sz(n+1){
        iota(fa.begin(), fa.end(), 0);
    }

    int find_p(int x){
        if(fa[x] == x) return x;
        return fa[x] = find_p(fa[x]);
    }

    bool merge(int a, int b){
        int pa = find_p(a);
        int pb = find_p(b);

        if(pa == pb) return false;

        if(sz[pb] > sz[pa]) swap(pa, pb);

        sz[pa] += sz[pb];
        cnt--;

        fa[pb] = pa;
        return true;
    }

    int same(int a, int b){
        return find_p(a) == find_p(b);
    }

    int size(int x){
        return sz[find_p(x)];
    }
};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, k;
    cin >> n >> k;

    vector<int> a(n+2);
    DSU dsu(n);

    multiset<int> mst;
    int ans1 = 0, ans2 = 0;

    for(int i=1; i<=n; i++){
        cin >> a[i];
        if(a[i]){
            dsu.sz[i] = 1;
            if(a[i-1]){
                mst.erase(mst.find(dsu.size(i-1)));
                dsu.merge(i-1, i);
            }
            mst.insert(dsu.size(i));
        }

    }

    if(mst.size()) ans1 += (*prev(mst.end()));
    if(mst.size()) ans2 += (*mst.begin());

    while(k--){
        int p;
        cin >> p;
        
        a[p] = 1;
        dsu.sz[p] = 1;

        if(a[p-1]){
            mst.erase(mst.find(dsu.size(p-1)));
            dsu.merge(p-1, p);
        }

        if(a[p+1]){
            mst.erase(mst.find(dsu.size(p+1)));
            dsu.merge(p, p+1);
        }

        mst.insert(dsu.size(p));

        ans1 += (*prev(mst.end()));
        ans2 += (*mst.begin());
    }

    cout << ans1 << '\n';
    cout << ans2 << '\n';

}