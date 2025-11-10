/*
There are N students and ith student likes all numbers in the range [li ,ri ], both inclusive. A number is good if it is liked by at least K students.

You are even Q queries. Each query consists of two numbers L, R. You have to find how many numbers in the range [L,R] is good.
*/

#include<bits/stdc++.h>
using namespace std;

const int N = 1e6 + 5;
vector<int> nums(N, 0);
vector<int> prefix_sum(N, 0);

void prep_prefix_sum(vector<pair<int, int>> &likes, int k) {
    for (auto i: likes) {
        int l = i.first;
        int r = i.second;

        // Partial Sum
        nums[l] ++; // Here num[1] represents 1 and not 2
        nums[r+1] --;
    }
    
    // Prefix Sum
    for (int i = 1; i < N; i++) {
        nums[i] += nums[i-1];
    }

    // Changing the array nums, 1 where the value is greater than k, else 0
    for (int i = 0; i < N; i++) {
        nums[i] = (nums[i] >= k);
    }

    // Now we will do the prefix sum for O(1) query
    for (int i = 1; i < N; i++) {
        prefix_sum[i] = prefix_sum[i-1] + nums[i];
    }
}

int query_good_num(int L, int R) {
    return prefix_sum[R] - prefix_sum[L-1]; // Inlcluding R and L as well
}
 
int main(){
    int n, k, q;
    cin >> n >> k >> q;
    vector<pair<int, int>> likes(n);
    int l, r;
    for (int i = 0; i < n; i++) {
        cin >> l >> r;
        likes[i] = {l, r};
    }
    prep_prefix_sum(likes, k);

    while(q--) {
        cin >> l >> r;
        cout << query_good_num(l, r) <<endl;
    }
    return 0;
}
