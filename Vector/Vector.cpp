#include "Vector.hpp"
#include <iostream>

int main()
{
    Vector<int> vect;
    
    if(vect.Empty())
        std::cout << "Nothing\n"; 
    
    vect.Push_Back(5);
    vect.Push_Back(6);
    vect.Push_Back(7);
    vect.Push_Back(8);

    for(int i = 0; i < vect.Size(); ++i)
    {
        std::cout << vect[i] << ' ';
    }
    std::cout << '\n';
    vect.Pop_Back();

    for(int i = 0; i < vect.Size(); ++i)
    {
        std::cout << vect[i] << ' ';
    }
    std::cout << '\n';

    Vector<int> copy = vect;

    for(int i = 0; i < copy.Size(); ++i)
        std::cout << copy[i] << ' ';

    std::cout << '\n';

    return 0;
}