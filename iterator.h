#ifndef ITERATOR_H
#define ITERATOR_H

template<typename T>
class m_vector;

template <typename T>
class Iterator{
    m_vector<T>* container;
    size_t index;
public:
    Iterator(m_vector<T> &container_obj, size_t index); //есть
    Iterator next(); //есть
    T value(); //есть
    bool is_end(); //есть
    Iterator<T>& operator++(); //есть testIteratorMethods
    T& operator*(); //есть testIteratorMethods
    bool operator==(Iterator<T> &b); //есть testIteratorMethods
    bool operator!=(Iterator<T> &b); //есть testIteratorMethods

};

template <typename T>
Iterator<T>::Iterator(m_vector<T>& container_obj, size_t index)
    : container(&container_obj)
{
    if (index > container_obj.get_length()) {
        throw("index can not be more then container length");
    }

    this->index = index;
}

template <typename T>
Iterator<T> Iterator<T>::next() {
    if (is_end()) {
        throw("container does not have more elements");
    }

    this->index++;
    return *this;
}

template <typename T>
T Iterator<T>::value() {
    if (is_end()) {
        throw("can not read end element");
    }

    return container->get_elem(this->index);
}

template <typename T>
bool Iterator<T>::is_end() {
    return this->index == container->get_length();
}

template <typename T>
Iterator<T>& Iterator<T>::operator++() {
    if (is_end()) {
        throw("container does not have more elements");
    }

    this->index++;
    return *this;
}

template <typename T>
T& Iterator<T>::operator*() {
    if (is_end()) {
        throw("container does not have more elements");
    }
    return container->get_elem(this->index);
}

template <typename T>
bool Iterator<T>::operator==(Iterator<T> &b) {
    return (this->index == b.index) && (this->container == b.container);
}

template <typename T>
bool Iterator<T>::operator!=(Iterator<T> &b) {
    return (this->index != b.index) || (this->container != b.container);
}

#endif // ITERATOR_H
