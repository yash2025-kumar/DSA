class Solution {
    public int longestArithmetic(int[] nums) {
        int n = nums.length;
        if (n <= 3) return n;

        int[] pre = new int[n];
        int[] suf = new int[n];
        pre[0] = 1;
        pre[1] = 2;
        int best = 2;

        // Longest arithmetic subarray ending at i
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                pre[i] = pre[i - 1] + 1;
            } else {
                pre[i] = 2;
            }
            best = Math.max(best, pre[i]);
        }

        // Longest arithmetic subarray starting at i
        suf[n - 1] = 1;
        suf[n - 2] = 2;
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                suf[i] = suf[i + 1] + 1;
            } else {
                suf[i] = 2;
            }
        }

        // Extend at boundaries
        best = Math.max(best, Math.max(suf[1] + 1, pre[n - 2] + 1));

        // Try replacing each middle element nums[i]
        for (int i = 1; i < n - 1; i++) {
            best = Math.max(best, Math.max(pre[i - 1] + 1, suf[i + 1] + 1));

            long gap = (long) nums[i + 1] - nums[i - 1];
            if (gap % 2 == 0) {
                long step = gap / 2;
                int merged = 3;
                if (i >= 2 && (long) nums[i - 1] - nums[i - 2] == step) {
                    merged += pre[i - 1] - 1;
                }
                if (i + 2 < n && (long) nums[i + 2] - nums[i + 1] == step) {
                    merged += suf[i + 1] - 1;
                }
                best = Math.max(best, merged);
            }
        }
        return best;
    }
}
