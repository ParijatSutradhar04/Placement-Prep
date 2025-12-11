/*
Description

You have been given an array A of N integers and M ranges. ith range is defined by the two integers li and ri, li≤ri.

Initially, array S is empty. For range i, add elements A[li],A[li+1]…..A[ri] in the array S. After adding all the elements in each of the range, sort the elements of S in ascending order.

You need to answer Q queries. Each query consists of a number K > 0. You have to find the Kth smallest element in S, i.e., the element at Kth position in sorted S.

It may be possible that the same element presents multiple times in S.
*/

#include<bits/stdc++.h>
#define vec vector<int>
using namespace std;

int get_element(int k, vector<vec> &pref) {
    if (pref.empty()) return -1;
    int low = 0, high = pref.size() - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (pref[mid][1] >= k) high = mid - 1;
        else low = mid + 1;
    }
    return (low >= pref.size()) ? -1: pref[low][0];
}

int main() {
    int t;
    cin >> t;
    while(t--) {
        int n, m, q;
        cin >> n >> m >> q;
        vec arr(n), diff(n+1);
        for (int i = 0; i < n; i++) cin >> arr[i];
        for (int i = 0; i < m; i++) {
            int l, r;
            cin >> l >> r;
            diff[l-1]++;
            diff[r]--;
        }
        for (int i = 1; i < n; i++) diff[i] += diff[i-1];

        map<int, int> valcnt;
        for (int i = 0; i < n; i++) {
            valcnt[arr[i]] += diff[i];
        }

        vector<vec> pref;
        int cnt = 0;
        for (auto &u: valcnt) {
            cnt += u.second;
            pref.push_back({u.first, cnt});
        }

        for (int i = 0; i < q; i++) {
            int k;
            cin >> k;
            cout << get_element(k, pref) << " ";
        }
        cout << endl;
    }
    return 0;
}