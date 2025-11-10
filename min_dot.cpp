#include<bits/stdc++.h>
#define ll long long
#define all(x) x.begin(), x.end()
#define mod 1000000007
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while(t--) {
        int n;
        cin >> n;
        vector<int> V(n), W(n);
        for (int i = 0; i < n; i++) cin >> V[i];
        for (int i = 0; i < n; i++) cin >> W[i];
        sort(all(V));
        sort(all(W));
        int dot = 0;
        for (int i = 0; i < n; i++) {
            dot += V[i] * W[n - i - 1];
        }
        cout << dot << endl;
    }
    
    return 0;
}
