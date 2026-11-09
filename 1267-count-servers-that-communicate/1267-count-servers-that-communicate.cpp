class Solution {
public:
    int countServers(vector<vector<int>>& grid) {
        int n=grid.size(), m=grid[0].size();
        vector<int> indexrowcount(n,0), indexcolcount(m,0);

        for(int i=0;i<n;i++) {
            for(int j=0;j<m;j++) {
                if(grid[i][j]==1) {
                    indexrowcount[i]++;
                    indexcolcount[j]++;
                }
            }
        }

        int ans=0;

        for(int i=0;i<n;i++) {
            for(int j=0;j<m;j++) {
                if(grid[i][j]==1 && (indexrowcount[i]>1 || indexcolcount[j]>1))
                    ans++;
            }
        }

        return ans;
    }
};