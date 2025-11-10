// There is an array of numbers where all the numbers are repeated twice except 1, and we need to find that number
// In case the numbers are repeated more than once it is best to use map (unordered or ordered) or there is a bitwise way as well

#include<bits/stdc++.h>
using namespace std;

int all_but_one_twice(vector<int> &nums) {
    int res = 0;
    for (int i: nums) {
        res = res ^ i;
    }
    cout << res << endl;
}

int all_but_one_trice(vector<int> &nums) {
    int maxim = *max_element(nums.begin(), nums.end());
    int i = 0, res = 0;
    while (maxim >> 1) {
        // count the # 1s in the ith bit position
        int count;
        for (int j: nums) {
            if (j & (1 << i)) count++;
        }
        if (count % 3 == 1) res = res | (1 << i);
    }
    return res;
}

int all_but_one_trice_opt(vector<int> &nums) {
    sort(nums.begin(), nums.end());
    int res, n = nums.size();
    for (int i = 1; i < n; i+=3) {
        if (nums[i] != nums[i-1]) res = nums[i-1];
        else if (i + 3 >= n) res = nums[n - 1];
    }
    return res;
}

int all_but_one_trice_opt2(vector<int> &nums) {
    int ones = 0, twos = 0;
    for (int i: nums) {
        ones = (ones ^ i) & (~twos);
        twos = (twos ^ i) & (~ones);
    }
    return ones;
}

int main() {
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int i = 0 ; i < n; i++) {
        cin >> nums[i];
    }
    

    return 0;
}