class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> freq(n + 1, 0);
        vector<int> gain(n + 1, 0);

        int minPrice = INT_MAX;

        // Count frequency of factors
        for (auto &x : items) {
            freq[x[0]]++;
            minPrice = min(minPrice, x[1]);
        }

        // Count how many items each factor can unlock
        for (int i = 1; i <= n; i++) {
            int cnt = 0;

            for (int j = i; j <= n; j += i) {
                cnt += freq[j];
            }

            gain[i] = cnt - 1;
        }

        vector<pair<int, int>> v;

        // Store profitable items
        for (auto &x : items) {
            int factor = x[0];
            int price = x[1];

            if (gain[factor] > 0 && 1LL * price <= 2LL * minPrice) {
                v.push_back({price, gain[factor]});
            }
        }

        // Sort by price
        sort(v.begin(), v.end());

        long long ans = 0;
        long long rem = budget;

        // Buy items which give free items
        for (auto &x : v) {
            long long price = x.first;
            long long cnt = x.second;

            long long take = min(cnt, rem / price);

            ans += 2 * take;
            rem -= take * price;
        }

        // Spend remaining budget on cheapest item
        ans += rem / minPrice;

        return ans;
    }
};