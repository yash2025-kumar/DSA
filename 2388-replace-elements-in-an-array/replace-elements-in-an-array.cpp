class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> indexMap;

        for(int i=0; i<nums.size(); i++) {
            indexMap[nums[i]] = i;
        }

        for(const auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            int idx = indexMap[oldVal];
            nums[idx] = newVal;

            indexMap.erase(oldVal);
            indexMap[newVal] = idx;
        }

        return nums;
    }
};