/*
Initalise a 2D matrix with 0; the queries are of the form (U, L, D, R, X) which means the coordinates of the top corner (U, L) and the bottom corner (D, R)
The task is add X to all the elements in the rectancle bounded by the 2 corners 
*/

#include<bits/stdc++.h>
using namespace std;

void display(auto &mat, string name="") {
    cout << "Display: " << name << endl;
    for (auto i: mat) {
        for (auto j: i) {
            cout << j << " ";
        }
        cout << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m, q;
    cin >> n >> m >> q;
    vector<vector<int>> nums(n, vector<int> (m, 0));
    while (q--) {
        int u, l, d, r, x;
        cin >> u >> l >> d >> r >> x;
        u--; l--; d--; r--;
        // Adding x to a an element has its effect on all the rectangle that is left and below it
        nums[u][l] += x;
        if (r+1 < m) nums[u][r+1] -= x;
        if (d+1 < n) nums[d+1][l] -= x;
        if (d+1 < n && r+1 < m) nums[d+1][r+1] += x;
    }
    
    // 2D prefix sum
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i != 0) nums[i][j] += nums[i-1][j];
            if (j != 0) nums[i][j] += nums[i][j-1];
            if (i != 0 && j != 0) nums[i][j] -= nums[i-1][j-1]; 
        }
    }
    display(nums, "Prefix Sum");

    return 0;
}
