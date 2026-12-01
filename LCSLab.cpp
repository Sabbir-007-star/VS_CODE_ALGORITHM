#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    string s1, s2;
    cin >> s1 >> s2; // পরীক্ষায় ফিক্সড স্ট্রিং থাকলে লিখবে: s1 = "ABCBDAB"; s2 = "BDCABA";

    int m = s1.length();
    int n = s2.length();
    int t[m + 1][n + 1];

    // ১. DP টেবিল তৈরি
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0)
                t[i][j] = 0;
            else if (s1[i - 1] == s2[j - 1])
                t[i][j] = t[i - 1][j - 1] + 1;
            else
                t[i][j] = max(t[i - 1][j], t[i][j - 1]);
        }
    }

    // ২. Backtracking করে LCS স্ট্রিং বের করা
    string lcs = "";
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (s1[i - 1] == s2[j - 1]) {
            lcs = s1[i - 1] + lcs; // সরাসরি সামনে যোগ হচ্ছে, তাই reverse() লাগবে না
            i--;
            j--;
        }
        else if (t[i - 1][j] > t[i][j - 1]) {
            i--;
        }
        else {
            j--;
        }
    }

    cout << "Length of LCS: " << t[m][n] << endl;
    cout << "LCS: " << lcs << endl;

    return 0;
}