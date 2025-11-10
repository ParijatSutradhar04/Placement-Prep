#include<bits/stdc++.h>
using namespace std;

bool check(int mid, int k, vector<int> &boards) {
    int painter = 1, curr = 0;
    for (int len: boards) {
        if (len > mid) return false;
        if (curr + len > mid) {
            painter++;
            curr = len;
            if (painter > k) return false;
        }
        else curr += len;
    }
    return true;
}

int binary_search(int k, vector<int> &boards) {
    int low = *max_element(boards.begin(), boards.end());
    int high = accumulate(boards.begin(), boards.end(), 0);
    int ans = 0;

    while(low <= high) {
        int mid = (high + low) / 2;
        if (check(mid, k, boards)) {
            ans = mid;
            high = mid - 1;
        }
        else {
            low = mid + 1;
        }
    }
    return ans;
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> boards(n);
    for (int i = 0; i < n; i++) cin >> boards[i];
    cout << binary_search(k, boards);
}