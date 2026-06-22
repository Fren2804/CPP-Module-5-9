#include "Serialize.hpp"

int main(void)
{
    int arr[5] = {3, 4, 5, 6, 7};
    Serialize s(23, "Francisco", arr);
    Serialize::Data* d = &s.getData();
    std::cout << d << std::endl;
    std::cout << *d << std::endl;

    uintptr_t pointer = s.serialize(d);
    std::cout << "Direction pointer serialize: " << pointer << std::endl;

    d = s.deserialize(pointer);
    std::cout << d << std::endl;
    std::cout << *d << std::endl;




    return 0;
}
