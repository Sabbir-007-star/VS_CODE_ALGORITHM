#include <bits/stdc++.h>
using namespace std;

int main()
{
    int a[] = {2, 3, 7, 8, 10};
    int n = 5, sum = 11;

    int dp[10][20] = {0};

    for(int i=0; i<=n; i++)
        dp[i][0] = 1;

    for(int i=1; i<=n; i++)
        for(int j=1; j<=sum; j++)
        {
            dp[i][j] = dp[i-1][j];

            if(j >= a[i-1])
                dp[i][j] = dp[i][j] || dp[i-1][j-a[i-1]];
        }

    cout << (dp[n][sum] ? "Yes" : "No");

    return 0;
}