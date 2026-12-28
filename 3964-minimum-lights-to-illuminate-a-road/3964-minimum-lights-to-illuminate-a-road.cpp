class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // Mark coverage of existing bulbs
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n, i + lights[i] + 1);

                diff[l]++;
                diff[r]--;
            }
        }

        int ans = 0, cover = 0, next = 0;

        // Greedy placement of additional bulbs
        for (int i = 0; i < n; i++) {
            cover += diff[i];

            if (cover == 0 && i >= next) {
                ans++;
                next = i + 3;
            }
        }

        return ans;
    }
};