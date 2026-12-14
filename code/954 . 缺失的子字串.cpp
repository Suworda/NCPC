#include <bits/stdc++.h>
using namespace std;
#define ll long long

int to_int(string s){
    int rst = 0;
    for(char c: s){
        rst = rst * 26 + (c - 'a' + 1);
    }
    return rst;
}

bitset<2000005> flag;

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    string s;
    cin >> s;
    int n = s.size();

    for(int l=0; l<n; l++){
        for(int len=1; l+len-1 < n && len <= 5; len++){
            int x = to_int(s.substr(l, len));
            if(x < 2000000) flag[x] = 1;
        }
    }

    for(int i=1 ;; i++){
        if(!flag[i]){
            string ans;
            int x = i;

            while(x > 0){
                x--;
                ans += char('a' + x % 26);
                x /= 26;
            }
            reverse(ans.begin(), ans.end());

            cout << ans << '\n';
            return 0;
        }
    }
}

// a -> 1
// z -> 26
// aa -> 27
// ab -> 28
// az -> 52
// ba -> 53