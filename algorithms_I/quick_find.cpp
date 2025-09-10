#include <bits/stdc++.h>
using namespace std;

class QuickFind {
    vector<int> arr;

public:
    QuickFind(int n) {
        arr.resize(n);
        for (int i = 0; i < n; ++i) arr[i] = i;
    }
    
    bool isConnected(int &x, int &y) {
        if (arr[x] == arr[y]) cout << x << " is connected to " << y << endl;
        else cout << x << " is not connected to " << y << endl;
        return arr[x] == arr[y];
    }

    void makeUnion(int &x, int &y) {
        int xid = arr[x], yid = arr[y];
        for (int i = 0; i < arr.size(); ++i) {
            if (arr[i] == xid) arr[i] = yid;
        }
    }
};

int main () {
    QuickFind qf(10);
    int a = 5, b = 6;
    qf.makeUnion(a, b);
    qf.isConnected(a, b);
    return 0;
}