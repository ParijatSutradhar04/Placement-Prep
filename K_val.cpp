/*
Description
You have been given an array A of N integers and M ranges. ith range is defined by the two integers li and ri, li≤ri.

Initially, array S is empty. For range i, add elements A[li],A[li+1]…..A[ri] in the array S. After adding all the elements in each of the range, sort the elements of S in ascending order.

You need to answer Q queries. Each query consists of a number K > 0. You have to find the Kth smallest element in S, i.e., the element at Kth position in sorted S.

It may be possible that the same element presents multiple times in S.


Solution Approach:

Instead of actually adding the subarrays to S and then sorting it, 
we can instead have it in compressed form with each numbers accompaniedby their frequencies as after the sort the numbers will appear together

So, we can pair the input array with their frequency, then store their frequency using partial sum technique
Then we sort the vector of pair with the first val and then find the prefix sum (cumsum) of the second val, that is the frequencies.

Now each query is basically, to get the first val for which the second value is greater than the second number which is a simple binary search problem
*/

#include<bits/stdc++.h>
#define ll long long
#define all(x) x.begin(), x.end()
#define mod 1000000007
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while(t--) {
        int n, m, q;
        cin >> n >> m >> q;
        vector<pair<int, int>> nums(n);

        for (int i = 0; i < n; i++) {
            cin >> nums[i].first;
            nums[i].second = 0;
        }
        
        for (int i = 0; i < m; i++) {
            int l, r;
            cin >> l >> r;
            l--; r--;
            nums[l].second ++;
            if (r + 1 < n) nums[r+1].second --;
        }
        
        for (int i = 1; i < n; i++) {
            nums[i].second += nums[i-1].second;
        }

        sort(all(nums));
        
        // Prefix sum of the second val
        for (int i = 1; i < n; i++) {
            nums[i].second += nums[i-1].second;
        }

        while (q--) {
            int k, res;
            cin >> k;
            if (k < 1 || k > nums[n-1].second) {
                cout << -1 << " ";
            } 
            else {
                int low = 0, high = n - 1, res = -1;
                while (low <= high) {
                    int mid = (low + high) / 2;
                    if (nums[mid].second >= k) {
                        res = mid;
                        high = mid - 1;
                    }
                    else {
                        low = mid + 1;
                    }
                } 
                if (res == -1) cout << -1 << " ";
                else cout << nums[res].first << " ";
            }
        }
        cout << endl;
    }
    
    return 0;
}
