#include <iostream>
#include <vector>

using namespace std;

int coinChangeWays(vector<int>& coins, int amount) {
    // Create a DP vector to store the number of ways to make each amount from 0 to 'amount'
    vector<int> dp(amount + 1, 0);
    dp[0] = 1;  // There is 1 way to make the amount 0 (by choosing no coins)

    // Iterate through each coin denomination
    for (int coin : coins) {
        for (int i = coin; i <= amount; ++i) {
            dp[i] += dp[i - coin];  // Update the number of ways to make amount i
        }
    }

    return dp[amount];  // Return the number of ways to make 'amount'
}

int main() {
    vector<int> coins = {1, 2, 5};  // Example coin denominations
    int amount = 5;
    std::cout << "Number of ways to make the amount " << amount << " is: " << coinChangeWays(coins, amount) << endl;
    return 0;
}
