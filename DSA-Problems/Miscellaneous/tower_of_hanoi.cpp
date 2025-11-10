#include<iostream>
using namespace std;

int towerOfHanoi(int n, int from, int to, int aux) {
    if (n == 0) return 0;
    int part = towerOfHanoi(n-1, from, aux, to);
    cout << "Move disk " << n << " from tower " << from << " to tower " << to << endl;
    return 1 + part + towerOfHanoi(n-1, aux, to, from);
    
}

int main() {
    int n;
    cin >> n;
    cout << towerOfHanoi(n, 1, 2, 3) << endl;
}