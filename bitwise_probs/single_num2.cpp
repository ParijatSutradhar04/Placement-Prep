/*
 In this case, in a array of numbers, there are exactly 2 distinct numbers and rest all are in pairs

 Solution:
 Let the distinct numbers be x and y. So total_xor of all the numbers in the array is x^y. 
 Now we find the first set bit in the total_xor; this gives the position of the 1st different bit in x and y; let that be i
 Now we take 2 buckets b1 and b2, and xor all the numbers that has ith position set in b1 and the rest in b2.
 It is guaranteed that x and y will be in seperate buckets, so b1 and b2 will store the 2 distinct numbers

*/

#include<bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> nums(n);
    int total_xor = 0;
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
        total_xor = total_xor ^ nums[i];
    }

    int first_set = total_xor ^ (total_xor & (total_xor - 1));
    int b1 = 0, b2 = 0;
    for (int i: nums) {
        if (i & first_set) b1 = b1 ^ i;
        else b2 = b2 ^ i;
    }
    cout << b1 << " " << b2 << endl;
    
    return 0;
}