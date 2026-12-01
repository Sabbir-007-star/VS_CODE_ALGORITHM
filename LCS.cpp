#include <bits/stdc++.h>
using namespace std;

int main() {
    string a = "ABC", b = "AC";
    string dp[105][105]; // সংখ্যার বদলে সরাসরি স্ট্রিং রাখছি

    for (int i = 1; i <= a.size(); i++) {
        for (int j = 1; j <= b.size(); j++) {
            if (a[i - 1] == b[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + a[i - 1]; // মিললে ক্যারেক্টার যোগ
            else if (dp[i - 1][j].size() > dp[i][j - 1].size())
                dp[i][j] = dp[i - 1][j]; // উপরের স্ট্রিং বড় হলে সেটা নেব
            else
                dp[i][j] = dp[i][j - 1]; // বামের স্ট্রিং বড় হলে সেটা নেব
        }
    }

    string lcs = dp[a.size()][b.size()];
    cout << "LCS Length: " << lcs.size() << endl;
    cout << "LCS String: " << lcs << endl;

    return 0;
}