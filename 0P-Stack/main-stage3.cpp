#include <iostream>
#include <chrono>
#include <vector>
#include <string>
#include "stack-exp.h"  // <-- use the modified stack with GrowthPolicy

using namespace std;

double time_n_pushes(unsigned n, GrowthPolicy policy) {
    stack<unsigned> s(policy);

    auto start_time = chrono::system_clock::now();

    for (unsigned i = 0; i < n; i++) {
        s.push(i);
    }

    auto stop_time = chrono::system_clock::now();
    chrono::duration<double> elapsed = stop_time - start_time;
    return elapsed.count(); // seconds
}

string policy_name(GrowthPolicy p) {
    switch (p) {
    case GrowthPolicy::Doubling:   return "doubling";
    case GrowthPolicy::PlusOne:    return "plus1";
    case GrowthPolicy::PlusTen:    return "plus10";
    case GrowthPolicy::TimesOnePt5:return "times1.5";
    }
    return "unknown";
}

int main() {
    vector<GrowthPolicy> policies = {
        GrowthPolicy::Doubling,
        GrowthPolicy::PlusOne,
        GrowthPolicy::PlusTen,
        GrowthPolicy::TimesOnePt5
    };

    // n values: 10k, 20k, ..., 100k
    vector<unsigned> ns;
    for (unsigned n = 10000; n <= 100000; n += 10000) {
        ns.push_back(n);
    }

    cout << "policy,n,avg_time_per_push_us" << endl;

    for (auto p : policies) {
        for (auto n : ns) {
            double total = 0.0;
            int trials = 5;
            for (int t = 0; t < trials; t++) {
                total += time_n_pushes(n, p);
            }
            double avg_time = total / trials;
            double avg_per_push_us = (avg_time / n) * 1e6;
            cout << policy_name(p) << ","
                 << n << ","
                 << avg_per_push_us << endl;
        }
    }

    return 0;
}
