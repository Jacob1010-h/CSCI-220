/*
 * hashtable.h
 *
 * A basic hashtable implementation.  This hashtable uses vectors,
 * rather than linked lists, to implement chaining.
 *
 * Author: Jacob Hotz
 */

#ifndef _HASHTABLE_PROJECT_H
#define _HASHTABLE_PROJECT_H

#include <cstddef>      // for size_t
#include <functional>   // for std::hash
#include <vector>       // for std::vector

/***
 * DO NOT put unscoped 'using namespace std;' in header files!
 * Instead put them at the beginning of class or function definitions
 * (as demonstrated below).
 */

template <class T, class H = std::hash<T>>
class hashtable {
public:
    // constructor
    hashtable();

    // basic hashset operations
    void insert(const T& key);
    void remove(const T& key);
    bool contains(const T& key);
    size_t size();

    // diagnostic functions
    double load_factor();

    // convenience method, invokes the "hash" template parameter
    // function object to get a hash code
    static size_t hash(const T &key) {
        H h;
        return h(key);
    }

private:
    std::vector<std::vector<T>> _table;   // chains
    size_t _size;
    static const size_t INITIAL_CAPACITY = 4;
    static constexpr double MAX_LOAD = 0.75;

    void rehash(size_t new_capacity);
};

template <class T, class H>
hashtable<T, H>::hashtable()
    : _table(INITIAL_CAPACITY), _size(0) {}

template <class T, class H>
void hashtable<T, H>::insert(const T& key) {
    if (contains(key)) return;

    if ((_size + 1) > MAX_LOAD * _table.size()) {
        rehash(_table.size() * 2);
    }

    size_t index = hash(key) % _table.size();
    _table[index].push_back(key);
    ++_size;
}

template <class T, class H>
void hashtable<T, H>::remove(const T& key) {
    size_t index = hash(key) % _table.size();
    std::vector<T>& chain = _table[index];

    for (size_t i = 0; i < chain.size(); ++i) {
        if (chain[i] == key) {
            chain.erase(chain.begin() + i);
            --_size;
            return;
        }
    }
}

template <class T, class H>
bool hashtable<T, H>::contains(const T& key) {
    size_t index = hash(key) % _table.size();
    const std::vector<T>& chain = _table[index];

    for (size_t i = 0; i < chain.size(); ++i) {
        if (chain[i] == key) return true;
    }
    return false;
}

template <class T, class H>
size_t hashtable<T, H>::size() {
    return _size;
}

template <class T, class H>
double hashtable<T, H>::load_factor() {
    return static_cast<double>(_size) / _table.size();
}

template <class T, class H>
void hashtable<T, H>::rehash(size_t new_capacity) {
    std::vector<std::vector<T>> new_table(new_capacity);

    // loop through keys and values. re-hash by the new capacity and push to a new table 
    for (size_t i = 0; i < _table.size(); ++i) {
        for (size_t j = 0; j < _table[i].size(); ++j) {
            size_t new_index = hash(_table[i][j]) % new_capacity;
            new_table[new_index].push_back(_table[i][j]);
        }
    }

    _table.swap(new_table);
}

#endif
