#include <bits/stdc++.h>
using namespace std;

/*
we just want to find out are two nodes connected or not
we can do like this that there aren't any intermediate nodes between the two
that is, after finding the root of any node, we can just set the parent of target node directly to the found root node
-> hence compressing the intermediate node lines / links

complexity ? 
-> number of array access: O(n + m log* (n)) -> log star -> [Hopcroft-Ulman, Tarjan] proposition
-> example: log*(2^65536) = 5
-> linear complexity with some constant
*/

class PathCompressionWeightedQuickUnion {
    vector<int> arr, sizes;

public:
    PathCompressionWeightedQuickUnion(int n) {
        arr.resize(n);
        sizes.resize(n, 1);
        for (int i = 0; i < n; ++i) arr[i] = i;
    }

    int root(int x) {                               // O(log(n))
        while (arr[x] != x) {
            arr[x] = arr[arr[x]];                   // compress
            x = arr[x];
        }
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