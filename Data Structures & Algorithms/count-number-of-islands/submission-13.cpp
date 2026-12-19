class Solution {
public:
    bool isValid(int i, int j, int &m, int &n)
    {
        return (i>=0 && i<m && j>=0 && j<n);
    }

    int row_next[4] = {0,0,-1,1};
    int col_next[4] = {-1,1,0,0};

    void DFS_recur(int i,int j,vector<vector<char>> &grid, vector<vector<bool>> & visited, int & m, int &n)
    {
        visited[i][j] = true;

        for(int x=0; x<4; x++)
        {
            int i1 = i + row_next[x];
            int j1 = j + col_next[x];

            if(isValid(i1,j1,m,n) && grid[i1][j1] == '1' && visited[i1][j1] == false)
            {
                DFS_recur(i1,j1,grid,visited,m,n);
            }
        }
        return;
    }
    int numIslands(vector<vector<char>>& grid) {
        /*
        approach:
        - this problem is similar to computing connected components in a disconnected graph using DFS algorithm
        - write a DFSRecur(src, adjacenceyMetric) function
            - to pick all unvisited neighbors of source
                - and do recursion
        Maintain a visited matric for each cell in matrix
        - if a cell is unvisited, then call DFSRecrus() with cell as source
            - and increment island count with cell as source
        time complexity: O(m*n): every node will be traversed exactly once in DFS
        aux space: O(m*n) for maintaining visited bool array. other variables will be passed as references
        */

        int m = grid.size();
        
        if(m==0)
        {
            return 0;
        }

        int n = grid[0].size();
        vector<vector<bool>> visited(m, vector<bool>(n, false));

        int islandCount = 0;

        for(int i=0; i<m; i++)
        {
            for(int j=0; j<n; j++)
            {
                if(visited[i][j] == false && grid[i][j] == '1')
                {
                    islandCount++;
                    DFS_recur(i,j,grid,visited,m,n);
                }
            }
        }

        return islandCount;
    }
};
