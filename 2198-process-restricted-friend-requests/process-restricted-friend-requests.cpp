#include <vector>
#include <numeric>

using namespace std;

class UnionFind {
private:
    vector<int> parent;
    vector<int> rank;

public:
    UnionFind(int n) : parent(n), rank(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Path compression
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            // Union by rank
            if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
    }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        UnionFind uf(n);
        vector<bool> result;
        result.reserve(requests.size());

        for (const auto& req : requests) {
            int rootU = uf.find(req[0]);
            int rootV = uf.find(req[1]);

            if (rootU == rootV) {
                // Already in the same friend group
                result.push_back(true);
                continue;
            }

            bool isValid = true;
            for (const auto& res : restrictions) {
                int rootX = uf.find(res[0]);
                int rootY = uf.find(res[1]);

                // Merging rootU and rootV would indirectly connect restricted pair (rootX, rootY)
                if ((rootU == rootX && rootV == rootY) || (rootU == rootY && rootV == rootX)) {
                    isValid = false;
                    break;
                }
            }

            if (isValid) {
                uf.unite(rootU, rootV);
            }
            result.push_back(isValid);
        }

        return result;
    }
};
