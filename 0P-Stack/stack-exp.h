#ifndef _STACK_EXP_H
#define _STACK_EXP_H

#include <cstddef>
#include <stdexcept>

enum class GrowthPolicy {
    Doubling,   // ×2
    PlusOne,    // +1
    PlusTen,    // +10
    TimesOnePt5 // ×1.5
};

template <typename T>
class stack {
public:
    stack(GrowthPolicy policy = GrowthPolicy::Doubling)
        : _policy(policy), _size(0), _capacity(1) {
        _data = new T[_capacity];
    }

    ~stack() { delete[] _data; }

    void push(const T &value) {
        if (_size == _capacity) {
            resize();
        }
        _data[_size++] = value;
    }

    void pop() {
        if (_size == 0) throw std::runtime_error("pop from empty stack");
        _size--;
    }

    T top() const {
        if (_size == 0) throw std::runtime_error("top from empty stack");
        return _data[_size - 1];
    }

    size_t size() const { return _size; }
    bool is_empty() const { return _size == 0; }

private:
    void resize() {
        int new_capacity = _capacity;
        switch (_policy) {
        case GrowthPolicy::Doubling:
            new_capacity = _capacity * 2;
            break;
        case GrowthPolicy::PlusOne:
            new_capacity = _capacity + 1;
            break;
        case GrowthPolicy::PlusTen:
            new_capacity = _capacity + 10;
            break;
        case GrowthPolicy::TimesOnePt5:
            new_capacity = static_cast<int>(_capacity * 1.5);
            if (new_capacity == _capacity) new_capacity++; // ensure progress
            break;
        }
        T *new_data = new T[new_capacity];
        for (int i = 0; i < _size; i++) {
            new_data[i] = _data[i];
        }
        delete[] _data;
        _data = new_data;
        _capacity = new_capacity;
    }

    GrowthPolicy _policy;
    T *_data;
    int _size;
    int _capacity;
};

#endif
