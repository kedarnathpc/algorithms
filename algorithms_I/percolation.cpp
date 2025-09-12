#include <bits/stdc++.h>
using namespace std;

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

    bool isConnected(int x, int y) {                // O(log(n))
        return root(x) == root(y);
    }
 
    void quickUnion(int x, int y) {                 // O(log(n))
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

class Percolation {
    // idx(): returns the index in the 1D array for the (row, col) in the 2D grid
    // is_valid(): checks if the (row, col) is within bounds
    // link_neighbors(): links the current cell with its open neighbors
    // open(): opens a cell and links it with its open neighbors
    // is_open(): checks if a cell is open
    // percolates(): checks if the system percolates

    int n;
    vector<vector<bool>> grid;
    int virtual_top, virtual_bottom;
    PathCompressionWeightedQuickUnion pcwf;

    int idx(int row, int col) { return row * n + col; }

    bool is_valid(int row, int col) { return row >= 0 && row < n && col >= 0 && col < n; }

    void link_neighbors(int row, int col, int new_row, int new_col) {
        if (!is_valid(new_row, new_col) || !grid[new_row][new_col]) return;
        pcwf.quickUnion(idx(row, col), idx(new_row, new_col));
    }

public:
    explicit Percolation(int n)
        : n(n),
          grid(n, vector<bool>(n, false)),
          pcwf(n * n + 2),             // ← construct with all nodes + 2 for virtual nodes
          virtual_top(n * n),
          virtual_bottom(n * n + 1) {}

    void open(int row, int col) {
        if (!is_valid(row, col) || grid[row][col]) return;
        grid[row][col] = true;

        if (row == 0) pcwf.quickUnion(idx(row, col), virtual_top);
        if (row == n - 1) pcwf.quickUnion(idx(row, col), virtual_bottom);

        link_neighbors(row, col, row - 1, col);
        link_neighbors(row, col, row + 1, col);
        link_neighbors(row, col, row, col - 1); 
        link_neighbors(row, col, row, col + 1); 
    }

    bool percolates() {
        return pcwf.isConnected(virtual_top, virtual_bottom);
    }
};