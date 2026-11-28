
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {

        int n = items.size();

        vector<int> dp(budget + 1, 0);

        int mn = INT_MAX;

        for (int i = 0; i < n; i++) {

            int factor = items[i][0];
            int price = items[i][1];

            mn = min(mn, price);

            // Count purchased + free items
            int cnt = 0;

            for (int j = 0; j < n; j++) {
                if (items[j][0] % factor == 0) {
                    cnt++;
                }
            }

            // 0/1 Knapsack
            for (int j = budget; j >= price; j--) {

                dp[j] = max(
                    dp[j],
                    dp[j - price] + cnt
                );
            }
        }

        int ans = 0;

        // Use remaining budget on cheapest item
        for (int i = 0; i <= budget; i++) {

            int extra = (budget - i) / mn;

            ans = max(ans, dp[i] + extra);
        }

        return ans;
    }
};
