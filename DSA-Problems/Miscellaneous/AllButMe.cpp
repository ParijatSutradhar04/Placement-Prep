#include<bits/stdc++.h>
using namespace std;

void allButMe(vector<float> &A, vector<float> &B, int start, int end) {
    if (end - start == 1) {
        B[start] = 1;
        return;
    }
    int mid = (start + end) / 2;
    allButMe(A, B, start, mid);
    allButMe(A, B, mid, end);

    float left_prod = A[start] * B[start];
    float right_prod = A[mid] * B[mid];
    for (int i = start; i < mid; i++) B[i] *= right_prod;
    for (int i = mid; i < end; i++) B[i] *= left_prod;
}
 
int main(){
    int n;
    cout << "Enter the number of elements: ";
    cin >> n;
    vector<float> A(n), B(n);
    cout << "Enter the elements: ";
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }
    
    allButMe(A, B, 0, n);

    cout << "The array after multiplying all elements except the current element is: ";
    for (int i = 0; i < n; i++) {
        cout << B[i] << " ";
    }
    
    return 0;
}