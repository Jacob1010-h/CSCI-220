#include <iostream>
#include <string>
#include <vector>

using namespace std;

int find_max(const vector<int>& numbers, int idx = 0) {
    // base case
    if (idx == numbers.size()) return 0;

    int n = numbers[idx];

    // get max of "tail" of vector
    int greatest = find_max(numbers, n + 1);
    if (n > greatest) greatest = n;

    return greatest;
}

int main() {
    vector<int> vec = { 3, 10, -20, 16, -2, 37, 12 };
    cout << find_max(vec) << endl;
}