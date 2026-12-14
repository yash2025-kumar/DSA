class Solution {
    public int countPyramids(int[][] grid) {
        return count(grid) + count(reverseRows(grid));
    }

    private int count(int[][] grid) {
        int m = grid.length;
        int n = grid[0].length;
        int[][] dp = new int[m][n];
        int total = 0;

        for(int i=m-1; i>=0; i--) {
            for(int j=0; j<n; j++) {
                if(grid[i][j] == 0) {
                    continue;
                }
                if(i==m-1 || j==0 || j==n-1) {
                    dp[i][j] = 1;
                }
                else {
                    int minChild = Math.min(dp[i + 1][j - 1], Math.min(dp[i + 1][j], dp[i + 1][j + 1]));
                    dp[i][j] = 1 + minChild;
                }
                if(dp[i][j] > 1) {
                    total += dp[i][j] - 1;
                }
            }
        }
        return total;
    }

    private int[][] reverseRows(int[][] grid) {
        int m = grid.length;
        int[][] rev = new int[m][];
        for(int i=0; i<m; i++) {
            rev[i] = grid[m-1-i].clone();
        }
        return rev;
    }
}