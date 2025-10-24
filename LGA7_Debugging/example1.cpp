#include <iostream>
#include <vector>

using namespace std;

int average_calc(int sum, int count) {
    if (count == 0) {
        return -1;
    }
    return sum / count;
}

int average_of_vec(vector<int> numbers) {
    int sum = 0;
    for (int x : numbers) {
        sum += x;
    }
    int avg = average_calc(sum, numbers.size());
    return avg;
}

int main() {
    vector<vector<int>> series = {{100, 100, 100, 100, 100},
                                  {0, 0, 0, 0},
                                  {},
                                  {100, -100, 0},
                                  {6, 147, 210, 93, 104, 44, 180}};
    for (const auto &v : series) {
        cout << average_of_vec(v) << endl;
    }

    return 0;
}
