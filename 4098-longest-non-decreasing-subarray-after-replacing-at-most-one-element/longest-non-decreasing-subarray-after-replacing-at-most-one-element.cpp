class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        if(n <= 2) return n;

        vector<int> right(n,1);
        for(int i=n-2; i>=0; i--) {
            if(nums[i] <= nums[i+1]) {
                right[i] = right[i+1] + 1;
            }
        }

        int ans = min(n, *max_element(right.begin(), right.end()) + 1);

        int left = 1;
        for(int i=1; i<n-1; i++) {
            if(nums[i-1] <= nums[i+1]) {
                ans = max(ans, left+1+right[i+1]);
            }

            if(nums[i-1] <= nums[i]) {
                left++;
            }
            else {
                left = 1;
            }
        }

        return ans;
    }
};