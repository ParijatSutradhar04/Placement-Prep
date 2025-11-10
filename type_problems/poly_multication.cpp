// Karatsuba Algorithm for multiplication of polynomials

#include<bits/stdc++.h>
#define ll long long
using namespace std;

vector<int> polyadd(const vector<int> &A, const vector<int> &B, int sign = 1) {
    vector<int> res(max(A.size(), B.size()), 0);
    for (int i = 0; i < A.size(); i++) res[i] += A[i];
    for (int i = 0; i < B.size(); i++) res[i] += B[i] * sign;
    return res;
}

vector<int> polysub(const vector<int> &A, const vector<int> &B) {
    return polyadd(A, B, -1);
}

vector<int> karatsuba(vector<int> &A, vector<int> &B) {
    int n = max(A.size(), B.size());
    if (n == 0) return {}; 

    if (n <= 2) { // Base Case
        vector<int> res(2 * n - 1, 0);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                res[i+j] += A[i] * B[j];
            }
        }
        return res;
    }

    int k = n / 2;
    // Pad both polynomials to same size
    while (A.size() < n) A.push_back(0);
    while (B.size() < n) B.push_back(0);

    vector<int> A0(A.begin(), A.begin() + k);
    vector<int> A1(A.begin() + k, A.end());
    vector<int> B0(B.begin(), B.begin() + k);
    vector<int> B1(B.begin() + k, B.end());

    auto z0 = karatsuba(A0, B0);
    auto z2 = karatsuba(A1, B1);
    auto p = polyadd(A0, A1);
    auto q = polyadd(B0, B1);
    auto z1 = karatsuba(p, q);
    z1 = polysub(polysub(z1, z0), z2);

    vector<int> res(2 * n - 1, 0);
    for (int i = 0; i < z0.size(); i++) res[i] += z0[i];
    for (int i = 0; i < z1.size(); i++) res[i+k] += z1[i];
    for (int i = 0; i < z2.size(); i++) res[i+2*k] += z2[i];
    return res;
}

void display(const vector<int> &nums) {
    for (int i: nums) cout << i << " ";
    cout << endl;
}

int main() {
    int t;
    cin >> t;
    while(t--) {
        int n;
        cin >> n;
        n++;
        vector<int> A(n), B(n);
        for (int i = 0; i < n; i++) cin >> A[i];
        for (int i = 0; i < n; i++) cin >> B[i];
        display(karatsuba(A, B));
    }
    return 0;
}