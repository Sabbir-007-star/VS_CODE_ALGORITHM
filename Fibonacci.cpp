#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n; // কয়টি পদ বের করতে চাও

    int prev2 = 0, prev1 = 1, current;

    cout << "Series: ";
    for (int i = 0; i < n; i++) {
        cout << prev2 << " ";
        current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }

    return 0;
}