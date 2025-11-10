/*
Given a 2d-array of dimension N*M and Q queries. In each query three integers x1, y1, L are given, 
you have to find the sum of the triangle ( check the image ) %10^9+7.

Assume that the value of cell outside the grid has value 0.
*/

#include<bits/stdc++.h>
#define mod 1000000007
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m, q;
    cin >> n >> m >> q;
    vector<vector<int>> nums(n, vector<int> (m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> nums[i][j];
        }
    }

    // Building a rectangular prefix sum
    vector<vector<int>> rect(n, vector<int>(m, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            rect[i][j] += nums[i][j];
            if (i > 0) rect[i][j] += rect[i-1][j];
            if (j > 0) rect[i][j] += rect[i][j-1];
            if (i > 0 && j > 0) rect[i][j] -= rect[i-1][j-1];
        }
    }

    // Building the triangular prefix sum: prefix[i][j] = nums[i][j] + prefix[i-1][j-1] + (prefix[i-1][j] - prefix[i-2][j-1])
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < m; j++) {
            nums[i][j] += nums[i-1][j];
            if (j > 0) nums[i][j] += nums[i-1][j-1];
            if (i > 1) nums[i][j] -= nums[i-2][j-1];
        }
    }

    while(q--) {
        int x, y, l;
        cin >> x >> y >> l;
        x--; y--;
        int res = nums[x][y];
        if (x - l > 0 && y - l + 1 > 0) {
            res -= rect[x - l][y];
            if (y - l > 0) res -= - rect[x - l][y - l + 1];
        }
        if (x - l > 0 && y - l > 0) res -= nums[x-l][y-l];

        cout << (res + mod) % mod << endl;
    }

    return 0;
}
