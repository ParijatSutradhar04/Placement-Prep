#include<bits/stdc++.h>
#define ll long long
#define all(x) x.begin(), x.end()
#define mod 1000000007
using namespace std;

int coin_comb(int target, vector<int> &coins) {
    vector<int> comb(target+1, 0);
    for (int i = 1; i <= target; i++) {
        for (int coin: coins) {
            if (i == coin) comb[i]++;
            if (i - coin >= 0 && comb[i - coin] >= 0) comb[i] += comb[i-coin];
        }
    }
    return comb[target];
}

int distinct_comb(int target, vector<int> &coins) {
    vector<int> comb(target+1, 0);
    for (int c: coins) {
        comb[c] = 1;
        for (int i = c+1; i <= target; i++) comb[i] += comb[i-c];
    }
    return comb[target];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, target;
    cin >> n >> target;
    vector<int> coins(n); 
    for (int i = 0; i < n; i++) cin >> coins[i];
    cout << coin_comb(target, coins) <<endl;
    cout << distinct_comb(target, coins) << endl;
    return 0;
}
