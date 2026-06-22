#include "Serialize.hpp"

/*std::cout << "Default constructor of Character" << std::endl;
std::cout << "Constructor of Character with name" << std::endl;
std::cout << "Copy constructor of Character" << std::endl;
std::cout << "Character assignment operator." << std::endl;
std::cout << "Default destructor of Character" << std::endl;*/

Serialize::Serialize(): _structData()
{
    std::cout << "Default constructor of Serialize" << std::endl;
}

Serialize::Serialize(int id, const std::string& name, int *array): _structData(id, name, array)
{
    std::cout << "Constructor of Serialize with params" << std::endl;
}

Serialize::Serialize(const Serialize& copySerialize): _structData(copySerialize._structData)
{
    std::cout << "Copy constructor of Serialize" << std::endl;
}

Serialize& Serialize::operator=(const Serialize& copySerialize)
{
    std::cout << "Serialize assignment operator." << std::endl;
    if (this != &copySerialize)
    {
        for (int i = 0; i < 5; i++)
        {
            _structData.array[i] = copySerialize._structData.array[i];
        }
    }
    return (*this);
}

uintptr_t Serialize::serialize(Data* ptr)
{
    return (reinterpret_cast<uintptr_t>(ptr));
}

Serialize::Data* Serialize::deserialize(uintptr_t raw)
{
    return (reinterpret_cast<Data*>(raw));
}

Serialize::Data& Serialize::getData()
{
    return (_structData);
}

Serialize::~Serialize()
{
    std::cout << "Default destructor of Serialize" << std::endl;
}

std::ostream& operator<<(std::ostream& os, Serialize& serialize)
{
    //NO copy reference
    Serialize::Data& structData = serialize.getData();

    os << "Id: " << structData.id << " Name: " << structData.name << std::endl;
    for (int i = 0; i < 5; i ++)
    {
        os << i << " - " << structData.array[i] << std::endl;
    }
    return (os);
}

std::ostream& operator<<(std::ostream& os, Serialize::Data& structData)
{
    os << "Id: " << structData.id << " Name: " << structData.name << std::endl;
    for (int i = 0; i < 5; i ++)
    {
        os << i << " - " << structData.array[i] << std::endl;
    }
    return (os);
}

