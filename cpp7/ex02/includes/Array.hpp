#pragma once

#include <iostream>

template <typename T>
class Array
{
private:
    T* _array;
    unsigned int _size;
public:
    Array();
    Array(unsigned int n);
    Array(const Array& copyArray);
    Array& operator=(const Array& copyArray);

    T& operator[](unsigned int i);
    const T& operator[](unsigned int i) const;
    unsigned int size() const;
    ~Array();
};

template <typename T>
Array<T>::Array(): _array(NULL), _size(0)
{
    std::cout << "Default constructor of Array" << std::endl;
}

template <typename T>
Array<T>::Array(unsigned int n): _array(new T[n]), _size(n)
{
    std::cout << "Constructor of Array with n" << std::endl;
}

template <typename T>
Array<T>::Array(const Array& copyArray): _array(new T[copyArray._size]), _size(copyArray._size)
{
    std::cout << "Copy constructor of Array" << std::endl;
}

template <typename T>
Array<T>& Array<T>::operator=(const Array<T>& copyArray)
{
    std::cout << "Array assignment operator." << std::endl;
    if (this != &copyArray)
    {
        delete[] _array;
        _size = copyArray._size;
        _array = new T[_size];
        for (unsigned int i = 0; i < _size; i ++)
        {
            _array[i] = copyArray._array[i];
        }
    }
    return (*this);
}

template <typename T>
Array<T>::~Array()
{
    std::cout << "Default destructor of Array" << std::endl;
    delete[] _array;
}

template <typename T>
T& Array<T>::operator[](unsigned int i)
{
    if (i >= _size)
        throw std::out_of_range("Index out of bounds");
    return (_array[i]);
}

template <typename T>
const T& Array<T>::operator[](unsigned int i) const
{
    if (i >= _size)
        throw std::out_of_range("Index out of bounds");
    return (_array[i]);
}

template <typename T>
unsigned int Array<T>::size() const
{
    return _size;
}

