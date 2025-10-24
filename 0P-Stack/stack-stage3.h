/*
 * stack-stage1.h
 *
 * Implements a simple stack class using dynamic arrays.
 * This may be implemented in 3 stages:
 *   Stage 1: non-template stack class storing strings,
 *            unsafe copies/assignments
 *   Stage 2: template stack class, unsafe copies/assignments
 *   Stage 3: template stack class, safe copies/assignments
 *
 * Note: no underflow detection is performed.  Performing pop() or top()
 * on an empty stack results in undefined behavior (possibly crashing your
 * program)!
 *
 * Author: Your Name
 */

#ifndef _STACK_H
#define _STACK_H

#include <cstddef> // for size_t
#include <string>  // for stage 1

/***
 * DO NOT put unscoped 'using namespace std;' in header files!
 * Instead use the std:: prefix where required in class definitions, as
 * demonstrated below.
 */

template <typename T> class stack {
public:
  T top() { return _data[_size - 1]; }

  // inline definitions, doing nothing at the moment
  void push(const T &s) {
    if (_size == _capacity) {
      int new_capacity = _capacity * 2;
      T *new_data = new T[new_capacity];

      for (int i = 0; i < _size; i++) {
        new_data[i] = _data[i];
      }

      delete[] _data;
      _data = new_data;
      _capacity = new_capacity;
    }
    _data[_size] = s;
    _size++;
  }

  void pop() {
    if (_size > 0) {
      _size--;
    }
  }

  stack &operator=(const stack &other) {
    if (this != &other) {
      delete[] _data;

      _capacity = other._capacity;
      _size = other._size;
      _data = new T[_capacity];
      for (int i = 0; i < _size; i++) {
        _data[i] = other._data[i];
      }
    }
    return *this;
  }

  size_t size() { return _size; }
  bool is_empty() { return _size == 0; }

  stack() {
    _capacity = 1;
    _size = 0;
    _data = new T[_capacity];
  }

  stack(const stack &other) {
    _capacity = other._capacity;
    _size = other._size;
    _data = new T[_capacity];
    for (int i = 0; i < _size; i++) {
      _data[i] = other._data[i];
    }
  }

  ~stack() { delete[] _data; }

private:
  T *_data;
  int _size;
  int _capacity;
};

#endif
