#ifndef SRC_HPP
#define SRC_HPP
#include <iostream>
#include <cstddef>

using std::cin;
using std::cout;
using std::endl;

struct Permutation { // 置换
    int* mapping; // 我觉得这里存啥你应该知道
    size_t size; // 上面那个数组的长度

    Permutation(size_t size) : size(size) {
        mapping = new int[size];
        for (size_t i = 0; i < size; ++i) {
            mapping[i] = (int)i;
        }
    }

    Permutation(const int* mapping, size_t size) : size(size) {
        this->mapping = new int[size];
        for (size_t i = 0; i < size; ++i) {
            this->mapping[i] = mapping[i];
        }
    }

    Permutation(const Permutation& other) : size(other.size) {
        mapping = new int[size];
        for (size_t i = 0; i < size; ++i) {
            mapping[i] = other.mapping[i];
        }
    }

    Permutation& operator=(const Permutation& other) {
        if (this != &other) {
            delete[] mapping;
            size = other.size;
            mapping = new int[size];
            for (size_t i = 0; i < size; ++i) {
                mapping[i] = other.mapping[i];
            }
        }
        return *this;
    }

    ~Permutation() {
        delete[] mapping;
    }

    void apply(int* permutation) const {
        int* temp = new int[size];
        for (size_t i = 0; i < size; ++i) {
            temp[i] = permutation[mapping[i]];
        }
        for (size_t i = 0; i < size; ++i) {
            permutation[i] = temp[i];
        }
        delete[] temp;
    }

    Permutation operator*(const Permutation& other) const {
        Permutation res(size);
        for (size_t i = 0; i < size; ++i) {
            res.mapping[i] = mapping[other.mapping[i]];
        }
        return res;
    }

    Permutation inverse() const {
        Permutation res(size);
        for (size_t i = 0; i < size; ++i) {
            res.mapping[mapping[i]] = (int)i;
        }
        return res;
    }

    friend std::ostream& operator<<(std::ostream& os, const Permutation& p) {
        // 这里重载了输出流，使得输出更方便。这里不需要修改代码。
        os << "[";
        for (size_t i = 0; i < p.size; ++i) {
            os << p.mapping[i];
            if (i < p.size - 1) {
                os << " ";
            }
        }
        os << "]";
        return os;
    }
};

struct Transposition { // 对换
    int a, b;

    Transposition() : a(0), b(0) {
    }

    Transposition(int a, int b) : a(a), b(b) {
    }

    void apply(int* permutation, size_t size) const {
        if (a < (int)size && b < (int)size) {
            int temp = permutation[a];
            permutation[a] = permutation[b];
            permutation[b] = temp;
        }
    }

    friend std::ostream& operator<<(std::ostream& os, const Transposition& t) {
        // 这里重载了输出流，使得输出更方便。这里不需要修改代码。
        os << "{" << t.a << " " << t.b << "}";
        return os;
    }

    Permutation toPermutation(size_t size) const {
        Permutation p(size);
        if (a < (int)size && b < (int)size) {
            p.mapping[a] = b;
            p.mapping[b] = a;
        }
        return p;
    }
};

struct Cycle { // 轮换
    int* elements;// 我也觉得这里存啥你应该知道
    size_t size;

    Cycle(const int* elements, size_t size) : size(size) {
        this->elements = new int[size];
        for (size_t i = 0; i < size; ++i) {
            this->elements[i] = elements[i];
        }
    }

    Cycle(const Cycle& other) : size(other.size) {
        elements = new int[size];
        for (size_t i = 0; i < size; ++i) {
            elements[i] = other.elements[i];
        }
    }

    Cycle& operator=(const Cycle& other) {
        if (this != &other) {
            delete[] elements;
            size = other.size;
            elements = new int[size];
            for (size_t i = 0; i < size; ++i) {
                elements[i] = other.elements[i];
            }
        }
        return *this;
    }

    ~Cycle() {
        delete[] elements;
    }

    void apply(int* permutation, size_t s) const {
        if (size < 2) return;
        int first_val = permutation[elements[0]];
        for (size_t i = 0; i < size - 1; ++i) {
            permutation[elements[i]] = permutation[elements[i+1]];
        }
        permutation[elements[size - 1]] = first_val;
    }

    friend std::ostream& operator<<(std::ostream& os, const Cycle& c) {
        // 这里重载了输出流，使得输出更方便。这里不需要修改代码。
        os << "{";
        for (size_t i = 0; i < c.size; ++i) {
            os << c.elements[i];
            if (i < c.size - 1) {
                os << " ";
            }
        }
        os << "}";
        return os;
    }

    Permutation toPermutation(size_t size) const {
        Permutation p(size);
        if (this->size < 2) return p;
        for (size_t i = 0; i < this->size; ++i) {
            p.mapping[elements[i]] = elements[(i + 1) % this->size];
        }
        return p;
    }
};


#endif