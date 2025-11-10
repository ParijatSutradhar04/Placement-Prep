/*
Given a 2D matrix, the queries are of the form (U, L, D, R) which means the coordinates of the top corner (U, L) and the bottom corner (D, R)
The task is to find the sum of all the elements in the rectancle bounded by the 2 corners 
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
    int m, n;
    cin >> n >> m;
    vector<vector<int>> nums(n, vector<int> (m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> nums[i][j];
        }
    }
    display(nums, "Initial matrix");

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
