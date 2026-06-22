template <typename T>
Array<T>::Array(): _array(NULL), _size(0) {}

template <typename T>
Array<T>::Array(unsigned int n): _array(new T[n]), _size(n) {}

template <typename T>
Array<T>::Array(const Array& copy): _array(new T[copy._size]), _size(copy._size)
{
    for (unsigned int i = 0; i < _size; ++i)
        _array[i] = copy._array[i];
}

template <typename T>
Array<T>& Array<T>::operator=(const Array& copy)
{
    if (this != &copy)
    {
        T* new_array = new T[copy._size];r
        for (unsigned int i = 0; i < copy._size; ++i)
            new_array[i] = copy._array[i];

        delete[] _array;
        _array = new_array;
        _size = copy._size;
    }
    return *this;
}


template <typename T>
Array<T>::~Array() { delete[] _array; }

template <typename T>
T& Array<T>::operator[](unsigned int i)
{
    if (i >= _size)
        throw std::out_of_range("Index out of bounds");
    return _array[i];
}

template <typename T>
const T& Array<T>::operator[](unsigned int i) const
{
    if (i >= _size)
        throw std::out_of_range("Index out of bounds");
    return _array[i];
}

template <typename T>
unsigned int Array<T>::size() const { return _size; }
