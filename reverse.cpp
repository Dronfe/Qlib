#include <bits/stdc++.h>
using namespace std;

int main() {

    int n;
    cin >> n;

    vector<int> v;
    stack<int> st;

    // Input
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;

        v.push_back(x);
        st.push(x);
    }

    // a) Reverse using STL reverse()
    vector<int> temp = v;

    reverse(temp.begin(), temp.end());

    cout << "Using reverse(): ";
    for(int x : temp) {
        cout << x << " ";
    }

    cout << "\n";

    // b) Reverse using stack
    cout << "Using stack: ";

    while(!st.empty()) {
        cout << st.top() << " ";
        st.pop();
    }

    cout << "\n";

    return 0;
}