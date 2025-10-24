/*
 * sorter.h
 *
 * Declares a template function:
 *    
 *   sorter() : k-way merge sort.
 * 
 * 
 * You may add other functions if you wish, but this template function
 * is the only one that need to be exposed for the testing code.
 * 
 * Authors: C. Painter-Wakefield & Tolga Can
 */

#ifndef _SORTER_H
#define _SORTER_H

#include <algorithm>
#include <string>
#include <cstddef>
#include <vector>

/***
 * DO NOT put unscoped 'using namespace std;' in header files!
 * Instead put them at the beginning of class or function definitions
 * (as demonstrated below).
 *
 * For more details, see the commentary at the top of
 *   tests/header-sans-using-namespace.h
 * in this project repo.
 */

template <class T>
void sorter(std::vector<T> &items, std::size_t k) {  
	using namespace std;

    int n = items.size();
    if (n <= 1) return;

    if (k > n) k = n;

    int base_size = n / k;
    int remainder = n % k;

    vector<vector<T>> parts;  
    parts.reserve(k);

    int start = 0;
    for (int i = 0; i < k; i++) {
        int size = base_size + (i < remainder ? 1 : 0);
        int end = start + size;

    	vector<T> sub(items.begin() + start, items.begin() + end);
        parts.push_back(sub);

        start = end;
    }

    for (int i = 0; i < k; i++) {
        sorter(parts[i], k);
    }

    items.clear();
    items.reserve(n);

    vector<int> idx(k);
    for (int i = 0; i < k; i++) {
        idx[i] = parts[i].size() - 1;
    }

    for (int count = 0; count < n; count++) {
        int maxIndex = -1;
        T maxValue;

        for (int i = 0; i < k; i++) {
            if (idx[i] >= 0) {
                if (maxIndex == -1 || parts[i][idx[i]] > maxValue) {
                    maxIndex = i;
                    maxValue = parts[i][idx[i]];
                }
            }
        }

        items.push_back(maxValue);
        idx[maxIndex]--;
    }

    reverse(items.begin(), items.end());
}
#endif
