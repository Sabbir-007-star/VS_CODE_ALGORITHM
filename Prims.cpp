#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n; // নোড সংখ্যা

    int g[10][10];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            cin >> g[i][j]; // এজ না থাকলে 0 ইনপুট দেবে
            if (g[i][j] == 0) g[i][j] = 999; // 0 কে 999 (অসীম) ধরে নিচ্ছি
        }

    int vis[10] = {0}, cost = 0;
    vis[0] = 1; // 0 নম্বর নোড ভিজিট করলাম

    for (int k = 0; k < n - 1; k++) { // n-1 বার লুপ চলবে
        int min = 999, a = 0, b = 0;

        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (vis[i] == 1 && vis[j] == 0 && g[i][j] < min) {
                    min = g[i][j];
                    a = i; b = j;
                }

        vis[b] = 1;
        cost += min;
        cout << a << " -> " << b << " = " << min << endl;
    }

    cout << "Total Cost: " << cost;
    return 0;
}