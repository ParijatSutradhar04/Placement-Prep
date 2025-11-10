// Number of bubble sort swaps required to sort the array is exactly equal to the number of inversions in the array

#include<bits/stdc++.h>
using namespace std;

int merge(vector<int> &nums, int low, int mid, int high) {
    vector<int> temp;
    int cnt = 0;
    int left = low, right = mid + 1;
    while (left <= mid && right <= high) {
        if (nums[left] > nums[right]) {
            cnt += mid - left + 1;
            temp.push_back(nums[right]);
            right++;
        }
        else {
            temp.push_back(nums[left]);
            left++;
        }
    }
    while(left <= mid) temp.push_back(nums[left++]);
    while(right <= high) temp.push_back(nums[right++]);
    
    for(int i = low; i <= high; i++) nums[i] = temp[i - low];
    return cnt;
}

int mergeSort(vector<int> &nums, int low, int high) {
    if (low >= high) return 0;
    int mid = (high + low) / 2;
    int cnt = 0;
    cnt += mergeSort(nums, low, mid);
    cnt += mergeSort(nums, mid+1, high);
    cnt += merge(nums, low, mid, high);   
    return cnt; 
}

void display(vector<int> &nums) {
    cout << "Display:  ";
    for (int i: nums) cout << i << " ";
    cout << endl;
}

int main() {
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    int cnt = mergeSort(nums, 0, n-1);
    display(nums);
    cout << cnt << endl;
    return 0;
}