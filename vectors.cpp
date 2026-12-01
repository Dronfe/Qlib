#include <bits/stdc++.h>
using namespace std;

int main() {

    int n;
    cin >> n;

    vector<int> v;

    // Input
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        v.push_back(x);
    }

    // a) Store in vector
    cout << "Vector: ";
    for(int x : v) {
        cout << x << " ";
    }
    cout << "\n";

    // b) Sort
    sort(v.begin(), v.end());

    cout << "Sorted: ";
    for(int x : v) {
        cout << x << " ";
    }
    cout << "\n";

    // c) Find a value
    int findVal;
    cin >> findVal;

    if(binary_search(v.begin(), v.end(), findVal)) {
        cout << findVal << " Found\n";
    }
    else {
        cout << findVal << " Not Found\n";
    }

    // d) Count occurrence
    int cntVal;
    cin >> cntVal;

    cout << "Count of " << cntVal << " = "
         << count(v.begin(), v.end(), cntVal) << "\n";

    // e) Sum
    int sum = accumulate(v.begin(), v.end(), 0);

    cout << "Sum = " << sum << "\n";

    // f) Reverse
    reverse(v.begin(), v.end());

    cout << "Reversed Vector: ";
    for(int x : v) {
        cout << x << " ";
    }
    cout << "\n";

    // g) Push reversed elements into stack
    stack<int> st;

    for(int x : v) {
        st.push(x);
    }

    // h) Print stack
    cout << "Stack contents: ";

    while(!st.empty()) {
        cout << st.top() << " ";
        st.pop();
    }

    cout << "\n";

    return 0;
}