class Solution {
    int dx[4] = {0, 0, 1, -1};
    int dy[4] = {1, -1, 0, 0};

    class DSU {
        int m;
        vector<int> parent;
        vector<int> size;

    public: 
        DSU(int n) {
            m = n * n;
            parent.resize(m, -1);
            size.resize(m, 1);
        }

        int getMaxSize() {
            int mxs = 1;
            for(int i = 0; i < m; i++) mxs = max(mxs, size[i]);
            return mxs; 
        }

        int getSize(int u) {
            return size[Find(u)];
        }

        int Find(int u) {
            if(parent[u] == -1)  return u;
            return parent[u] = Find(parent[u]);
        }

        int Union(int u, int v) {
            int pu = Find(u);
            int pv = Find(v);

            if(pu == pv)  return size[pu];

            if(size[pu] < size[pv]) swap(pu, pv);

            parent[pv] = pu;
            size[pu] += size[pv];

            return size[pu];
        }
    };
public:
    int largestIsland(vector<vector<int>>& grid) {
        int n = grid.size();
        DSU* dsu = new DSU(n);

        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                if(grid[i][j] == 0) continue;

                for(int k = 0; k < 4; k++) {
                    int x = i + dx[k];
                    int y = j + dy[k];

                    if((x < 0 || x >= n) || (y < 0 || y >= n)) continue;
                    if(grid[x][y] == 0) continue;

                    dsu->Union(i * n + j, x * n + y);
                }
            }
        }

        int largestIsland = dsu->getMaxSize();
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                if(grid[i][j] == 1) continue;
                
                unordered_set<int> island;
                int islandSize = 0;

                for(int k = 0; k < 4; k++) {
                    int x = i + dx[k];
                    int y = j + dy[k];

                    if((x < 0 || x >= n) || (y < 0 || y >= n)) continue;
                    if(grid[x][y] == 0) continue;

                    int pid = dsu->Find(x * n + y);
                    if(island.find(pid) == island.end()) {
                        islandSize += dsu->getSize(pid);
                        island.insert(pid);
                    }
                }

                largestIsland = max(largestIsland, islandSize + 1);
            }
        }

        return largestIsland;
    }
};