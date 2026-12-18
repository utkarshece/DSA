class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> prefN(n + 1, 0);
        vector<long long> prefC(n + 1, 0);

        // Prefix sums
        for (int i = 0; i < n; i++) {
            prefN[i + 1] = prefN[i] + nums[i];
            prefC[i + 1] = prefC[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[n] = 0;

        // DP from right to left
        for (int i = n - 1; i >= 0; i--) {
            for (int j = i; j < n; j++) {

                long long sumN = prefN[j + 1];
                long long sumC = prefC[j + 1] - prefC[i];

                long long curr = sumN * sumC
                               + 1LL * k * (prefC[n] - prefC[i])
                               + dp[j + 1];

                dp[i] = min(dp[i], curr);
            }
        }

        return dp[0];
    }
};