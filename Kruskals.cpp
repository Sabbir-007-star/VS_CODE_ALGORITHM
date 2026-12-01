#include <iostream>
using namespace std;

int main() {
    int n, e;
    cin >> n >> e; // নোড ও এজ সংখ্যা

    int u[20], v[20], w[20], p[20];

    for (int i = 0; i < e; i++)
        cin >> u[i] >> v[i] >> w[i];

    // ১. ওয়েট অনুযায়ী ছোট থেকে বড় সাজানো (Bubble Sort)
    for (int i = 0; i < e - 1; i++) {
        for (int j = 0; j < e - i - 1; j++) {
            if (w[j] > w[j + 1]) {
                swap(w[j], w[j + 1]);
                swap(u[j], u[j + 1]);
                swap(v[j], v[j + 1]);
            }
        }
    }

    // ২. শুরুতে সবাই নিজের প্যারেন্ট
    for (int i = 0; i <= n; i++)
        p[i] = i;

    // ৩. সাইকেল না হলে এজ নেওয়া
    int cost = 0;
    for (int i = 0; i < e; i++) {
        int a = u[i], b = v[i];

        while (p[a] != a) a = p[a]; // u এর রুট বের করা
        while (p[b] != b) b = p[b]; // v এর রুট বের করা

        if (a != b) { // রুট আলাদা মানে সাইকেল নেই
            p[a] = b;
            cost += w[i];
            cout << u[i] << " - " << v[i] << " : " << w[i] << endl;
        }
    }

    cout << "Minimum Cost: " << cost;
    return 0;
}