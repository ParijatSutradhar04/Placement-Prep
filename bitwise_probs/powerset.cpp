#include<bits/stdc++.h>
#define ll long long
using namespace std;

void display(auto &arr) {
    for (auto i: arr) {
        for (auto j: i) {
            cout << j << " ";
        }
        cout << endl;
    }
}

int main() {
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    ll powerset_size = 1 << n;
    vector<vector<int>> powerset(powerset_size, vector<int>());
    for (int i = 0; i < powerset_size; i++) {
        // i maintains the bits that represents if nums[i] will be in the list or not
        vector<int> list;
        for (int j = 0; j < n; j++) {
            // Check if the jth bit of i is set or not;
            if (i & (1 << j)) list.push_back(nums[j]);
        }
        powerset[i] = list;
    }
    display(powerset);
    return 0;
}