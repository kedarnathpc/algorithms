#include <bits/stdc++.h>
using namespace std;

/*
quick find and quick union are too slow.
quick union can make single path long tree -> linear
to avoid long trees

Instead:
1. keep track of size of each component (number of objects in it)
2. merge or balance the root of smaller component to the root of larger component
    -> the tree will have log(n) depth
*/

class WeightedQuickUnion {
    vector<int> arr, sizes;

public:
    WeightedQuickUnion(int n) {
        arr.resize(n);
        sizes.resize(n, 1);
        for (int i = 0; i < n; ++i) arr[i] = i;
    }

    int root(int x) {                               // O(log(n))
        while (arr[x] != x) x = arr[x];
        return x;
    }    

    bool isConnected(int &x, int &y) {              // O(log(n))
        return root(x) == root(y);
    }
 
    void quickUnion(int &x, int &y) {               // O(log(n))
        int root_x = root(x), root_y = root(y);
        if (root_x == root_y) return;
        if (sizes[root_x] < sizes[root_y]) {
            sizes[root_y] += sizes[root_x];
            arr[root_x] = root_y;
        } else {
            sizes[root_x] += sizes[root_y];
            arr[root_y] = root_x;
        }
    }
};