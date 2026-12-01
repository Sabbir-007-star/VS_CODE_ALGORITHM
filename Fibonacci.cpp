#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n; // কয়টি পদ বের করতে চাও

    int prev2 = 0, prev1 = 1, cur;

    cout << "Series: ";
    for (int i = 0; i < n; i++) {
        cout << prev2 << " ";
        cur = prev1 + prev2;
        prev2 = prev1;
        prev1 = cur;
    }

    return 0;
}