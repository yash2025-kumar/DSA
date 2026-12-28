class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n+1, 0);

        for(int i=0; i<n; i++) {
            int v = lights[i];
            if(v > 0) {
                int left = max(0, i-v);
                int right = min(n-1, i+v);
                diff[left] += 1;
                diff[right+1] -= 1;
            }
        }

        int currentCoverage = 0;
        int darkCount = 0;
        int additionalBulbs = 0;

        for(int i=0; i<n; i++) {
            currentCoverage += diff[i];
            if(currentCoverage == 0) {
                darkCount++;
            }
            else {
                additionalBulbs += (darkCount + 2) / 3;
                darkCount = 0;
            }
        }

        additionalBulbs += (darkCount + 2) / 3;

        return additionalBulbs;
    }
};