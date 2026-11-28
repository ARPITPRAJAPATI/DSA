class Solution {
  public:
    int helper(vector<int>& height ,int i,vector<int>&dp){
        if(i==0){
            return 0;
        }
        if(dp[i] != -1) return dp[i];
        int left = helper(height,i-1,dp) + abs(height[i]-height[i-1]);
        int right = INT_MAX;
        if(i>1)
        right= helper(height,i-2,dp)+abs(height[i]-height[i-2]);

        return dp[i]= min(left,right);

    }
    int minCost(vector<int>& height) {

       
        int n=height.size();
        vector<int> dp(n, -1);

        return helper(height,n-1,dp);
    }
};
