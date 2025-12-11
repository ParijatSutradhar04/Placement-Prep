#include<bits/stdc++.h>
using namespace std;

int find_switch(vector<int> arr) {
    int low = 0, high = arr.size() - 1, mid = low;
    while(low <= high) {
        mid = (low + high) / 2;
        if (mid > 0 && arr[mid] > arr[mid - 1]) low = mid + 1;
        else high = mid - 1;
    }
    return mid;
}

int binary_search(vector<int> arr, int q, int start, int end, bool rev = false) {
    int low = start, high = end, mid = low;
    while (low <= high) {
        mid = (low + high) / 2;
        if (arr[mid] == q) return mid;
        else if (!rev) {
            if (arr[mid] > q) high = mid - 1;
            else low = mid + 1;
        }
        else {
            if (arr[mid] > q) low = mid + 1;
            else high = mid - 1;
        }
    }
    return -1;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, q;
        cin >> n >> q;
        vector<int> arr(n);
        for (int i = 0; i < n; i++) cin >> arr[i];
        int k = find_switch(arr);
        while (q--) {
            int num;
            cin >> num;
            int first = binary_search(arr, num, 0, k-1) + 1;
            int second = binary_search(arr, num, k, n-1, true) + 1;
            if (first) cout << first << " ";
            if (second) cout << second;
            cout << endl;
        }
    }
    return 0;
}