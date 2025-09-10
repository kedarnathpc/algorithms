#include <bits/stdc++.h>
using namespace std;

class QuickUnion {
    vector<int> arr;

public:
    QuickUnion(int n) {
        arr.resize(n);
        for (int i = 0; i < n; ++i) arr[i] = i;
    }

    int root(int x) {
        while (arr[x] != x) x = arr[x];
        return x;
    }    

    bool isConnected(int &x, int &y) {
        return root(x) == root(y);
    }
 
    void quickUnion(int &x, int &y) {
        arr[root(x)] = root(y);
    }
};

int main () {
    QuickUnion qu(10);
    int a = 5, b = 6;
    qu.quickUnion(a, b);
    if (qu.isConnected(a, b)) cout << a << " is connected to " << b << endl;
    else cout << a << " is not connected to " << b << endl;
    return 0;
}