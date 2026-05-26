#ifndef MATH_VECTOR_H
#define MATH_VECTOR_H

#include "iterator.h"

#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <stdexcept>

//деструктор, копирующий и перемещающий конструкторы, копирующее и перемещающее присваивание
template<typename T>
class Iterator;

template<typename T>
class m_vector {
private:
    T* data;
    int length;

public:
    //конструкторы + правило 5 :\ ======================
    m_vector(int length); //testConstructorGetters()
    ~m_vector();
    m_vector(const m_vector<T>& vect); //testCopyConstructorAndAssignment
    m_vector(m_vector<T>&& vect); //testMoveConstructorAndAssignment
    m_vector(std::initializer_list<T> lst); //testInitializerListConstructor()

    m_vector<T>& operator=(const m_vector<T>& lst); //testCopyConstructorAndAssignment()
    m_vector<T>& operator=(m_vector<T>&& lst); //testMoveConstructorAndAssignment

    //доступ :/ ========================================
    int get_length() const; //testConstructorGetters()
    void set_elem(int index, const T& elem); //testSetGetElemAndBrackets
    T& get_elem(int index) const; //testSetGetElemAndBrackets
    T* to_array();  //testToArray
    T& operator[](int index); //testSetGetElemAndBrackets

    // сравнение :| ====================================

    bool operator==(const m_vector<T>& vect) const; //testEqualityOperators
    bool operator!=(const m_vector<T>& vect) const; //testEqualityOperators

    // арифм операторы :) ==============================

    m_vector<T>& operator+=(const m_vector<T>& vect); //testArithmeticAssignments
    m_vector<T>& operator-=(const m_vector<T>& vect);
    m_vector<T>& operator*=(const T& val);
    m_vector<T>& operator/=(const T& val);

    //бин операторы :( =================================

    template<typename _T>
    friend m_vector<_T> operator+(const m_vector<_T>& v1, const m_vector<_T>& v2); //testBinaryOperators

    template<typename _T>
    friend m_vector<_T> operator-(const m_vector<_T>& v1, const m_vector<_T>& v2);

    template<typename _T>
    friend m_vector<_T> operator*(const m_vector<_T>& v1, const _T& val);

    template<typename _T>
    friend m_vector<_T> operator/(const m_vector<_T>& v1, const _T& val);

    template<typename _T>
    friend std::ostream& operator<<(std::ostream& os, const m_vector<_T>& lst); //testOutputStreamOperator

    // итератор :№ ======================================

    Iterator<T> iterator_begin(); //testIteratorMethods
    Iterator<T> iterator_end(); //testIteratorMethods
};

template<typename T>
m_vector<T>::m_vector(int length) {
    if (length < 0) {
        throw std::invalid_argument("length cannot be negative");
    }
    this->length = length;
    data = (length == 0) ? nullptr : new T[length]();
}

template<typename T>
m_vector<T>::~m_vector() {
    delete[] data;
}

template<typename T>
m_vector<T>::m_vector(const m_vector<T>& vect) : length(vect.length) {
    data = (length == 0) ? nullptr : new T[length]();
    for (int i = 0; i < length; ++i) {
        data[i] = vect.data[i];
    }
}

template<typename T>
m_vector<T>::m_vector(m_vector<T>&& vect) : data(vect.data), length(vect.length) {
    vect.data = nullptr;
    vect.length = 0;
}

template <typename T>
m_vector<T>::m_vector(std::initializer_list<T> lst) : data(lst.size() <= 0 ? nullptr : new T[lst.size()]), length(lst.size()) {
    int i = 0;
    for (const T& elem : lst) {
        data[i++] = elem;
    }
}

template<typename T>
m_vector<T>& m_vector<T>::operator=(const m_vector<T>& other) {
    delete[] data;

    length = other.length;
    if (length == 0) {
        data = nullptr;
    } else {
        data = new T[length]();
        for (int i = 0; i < length; ++i) {
            data[i] = other.data[i];
        }
    }
    return *this;
}

template<typename T>
m_vector<T>& m_vector<T>::operator=(m_vector<T>&& other) {
    delete[] data;

    data = other.data;
    length = other.length;

    other.data = nullptr;
    other.length = 0;

    return *this;
}

template<typename T>
int m_vector<T>::get_length() const {
    return length;
}

template<typename T>
void m_vector<T>::set_elem(int index, const T& elem) {
    if (index < 0 || index >= length) {
        throw std::out_of_range("index out of range");
    }
    data[index] = elem;
}

template<typename T>
T& m_vector<T>::get_elem(int index) const {
    if (index < 0 || index >= length) {
        throw std::out_of_range("index out of range");
    }
    return data[index];
}

template<typename T>
T* m_vector<T>::to_array() {
    T* arr = new T[length];
    for (int i = 0; i < length; ++i) {
        arr[i] = data[i];
    }
    return arr;
}

template<typename T>
T& m_vector<T>::operator[](int index) {
    if (index < 0 || index >= length) {
        throw std::out_of_range("index out of range");
    }
    return data[index];
}

template <typename T>
bool m_vector<T>::operator==(const m_vector<T>& vect) const{
    bool equal = this->length == vect.length;

    for (int i = 0; equal &&  i < vect.length; ++i) {
        if (this->get_elem(i) != vect.get_elem(i)) {
            equal = false;
        }
    }
    return equal;
}

template<typename T>
bool m_vector<T>::operator!=(const m_vector<T>& vect) const {
    return !(*this == vect);
}

template<typename T>
m_vector<T>& m_vector<T>::operator+=(const m_vector<T>& vect) {
    if (vect.get_length() != length) {
        throw std::invalid_argument("lengths of the vectors must be equal");
    } else {
        for (int i = 0; i < vect.get_length(); ++i) {
            data[i] += vect.data[i];
        }
    }

    return *this;
}

template<typename T>
m_vector<T>& m_vector<T>::operator-=(const m_vector<T>& vect) {
    if (vect.get_length() != length) {
        throw std::invalid_argument("lengths of the vectors must be equal");
    } else {
        for (int i = 0; i < vect.get_length(); ++i) {
            data[i] -= vect.data[i];
        }
    }

    return *this;
}

template<typename T>
m_vector<T>& m_vector<T>::operator*=(const T& val) {
    for (int i = 0; i < get_length(); ++i) {
        data[i] *= val;
    }
    return *this;
}

template<typename T>
m_vector<T>& m_vector<T>::operator/=(const T& val) {
    if (val == 0) {
        throw std::invalid_argument("division by zero");
    }
    for (int i = 0; i < get_length(); ++i) {
        data[i] /= val;
    }
    return *this;
}

template<typename T>
m_vector<T> operator+(const m_vector<T>& v1, const m_vector<T>& v2) {
    if (v1.get_length() != v2.get_length()) {
        throw std::invalid_argument("lengths of the vectors must be equal");
    }
    m_vector<T> result(v1.get_length());
    for (int i = 0; i < v1.get_length(); ++i) {
        result.data[i] = v1.data[i] + v2.data[i];
    }
    return result;
}

template<typename T>
m_vector<T> operator-(const m_vector<T>& v1, const m_vector<T>& v2) {
    if (v1.get_length() != v2.get_length()) {
        throw std::invalid_argument("lengths of the vectors must be equal");
    }
    m_vector<T> result(v1.get_length());
    for (int i = 0; i < v1.get_length(); ++i) {
        result.data[i] = v1.data[i] - v2.data[i];
    }
    return result;
}

template<typename T>
m_vector<T> operator*(const m_vector<T>& v1, const T& val) {
    m_vector<T> result(v1.get_length());
    for (int i = 0; i < v1.get_length(); ++i) {
        result.data[i] = v1.data[i] * val;
    }
    return result;
}

template<typename T>
m_vector<T> operator/(const m_vector<T>& v1, const T& val) {
    if (val == 0) {
        throw std::invalid_argument("division by zero");
    }
    m_vector<T> result(v1.get_length());
    for (int i = 0; i < v1.get_length(); ++i) {
        result.data[i] = v1.data[i] / val;
    }
    return result;
}

template<typename T>
std::ostream& operator<<(std::ostream& os, const m_vector<T>& lst) {
    os << "[";
    for (int i = 0; i < lst.get_length(); ++i) {
        os << lst.data[i];
        if (i != lst.get_length() - 1)
            os << ", ";
    }
    os << "]";
    return os;
}


template<typename T>
Iterator<T> m_vector<T>::iterator_begin() {
    return Iterator<T>(*this, 0);
}

template<typename T>
Iterator<T> m_vector<T>::iterator_end() {
    return Iterator<T>(*this, get_length());
}

#endif // MATH_VECTOR_H
