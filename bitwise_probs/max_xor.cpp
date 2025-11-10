// Given an array of numbers, find the maximum possible xor of any two numbers from the array

#include<bits/stdc++.h>
using namespace std;

struct TrieNode {
    TrieNode* child[2];
    TrieNode() {
        child[0] = nullptr;
        child[1] = nullptr;
    }
};

class Trie {
    TrieNode* root;
    public:
    Trie() {
        root = new TrieNode();
    }

    void insert(int num) {
        TrieNode* newNode = root;
        for (int i = 31; i >= 0; i--) {
            int bit = (num >> i) & 1;
            if (!newNode->child[bit]) newNode->child[bit] = new TrieNode();
            newNode = newNode->child[bit];
        }
    }

    int getmaxXor(int num) {
        int maxXor = 0;
        TrieNode* newNode = root;
        for (int i = 31; i >= 0; i--) {
            int bit = (num >> i) & 1;
            if (newNode->child[1 - bit]) {
                maxXor |= 1 << i;
                newNode = newNode->child[1 - bit];
            }
            else {
                newNode = newNode->child[bit];
            }
        }
        return maxXor;
    }
};

int main() {
    int n;
    cin >> n;
    vector<int> nums(n);
    Trie* root = new Trie();
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
        root->insert(nums[i]);
    }

    int maxXor = 0;
    for (int i: nums) {
        int xorVal = root->getmaxXor(i);
        if (xorVal > maxXor) maxXor = xorVal;
    }
    cout << maxXor << endl;
    return 0;
}