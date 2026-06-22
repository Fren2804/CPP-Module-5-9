#pragma once

#include <iostream>
#include <stdint.h>

class Serialize
{
public:
    struct Data
    {
        const int id;
        const std::string name;
        int array[5];
        Data()
        : id(0), name("")
        {
            for (int j = 0; j < 5; ++j)
                array[j] = 0;
        }
        Data(int i, const std::string& n, const int arr[5])
        : id(i), name(n)
        {
            for (int j = 0; j < 5; ++j)
                array[j] = arr[j];
        }
        Data(const Data& copyData)
        : id(copyData.id), name(copyData.name)
        {
            for (int j = 0; j < 5; ++j)
                array[j] = copyData.array[j];
        }


    };
private:
    Data _structData;
public:
    Serialize();
    Serialize(int id, const std::string& name, int *array);
    Serialize(const Serialize& copySerialize);
    Serialize& operator=(const Serialize& copySerialize);
    ~Serialize();
    Data& getData();
    static uintptr_t serialize(Data* ptr);
    static Data* deserialize(uintptr_t raw);
};

std::ostream& operator<<(std::ostream& os, Serialize& serialize);
std::ostream& operator<<(std::ostream& os, Serialize::Data& structData);