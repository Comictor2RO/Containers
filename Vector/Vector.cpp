#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include "Vector.hpp"

template <typename T>
void PrintVector(const Vector<T>& v, const std::string& name)
{
    std::cout << name << " = [ ";
    for (std::size_t i = 0; i < v.Size(); ++i)
        std::cout << v[i] << ' ';
    std::cout << "]  size=" << v.Size()
              << " capacity=" << v.Capacity() << '\n';
}

int main()
{
    std::cout << "===== Default constructor =====\n";
    Vector<int> v;
    PrintVector(v, "v");
    std::cout << "Empty: " << v.Empty() << "\n\n";

    std::cout << "===== Push_Back =====\n";
    v.Push_Back(10);
    v.Push_Back(20);
    v.Push_Back(30);
    PrintVector(v, "v");

    std::cout << "\n===== Operator[] / At / Front / Back / Data =====\n";
    std::cout << "v[1] = " << v[1] << '\n';
    std::cout << "v.At(2) = " << v.At(2) << '\n';
    std::cout << "Front = " << v.Front() << '\n';
    std::cout << "Back = " << v.Back() << '\n';
    std::cout << "Data()[0] = " << v.Data()[0] << '\n';

    std::cout << "\n===== Reserve =====\n";
    v.Reserve(10);
    PrintVector(v, "v");

    std::cout << "\n===== Resize bigger =====\n";
    v.Resize(6);
    PrintVector(v, "v");

    std::cout << "\n===== Resize bigger with value =====\n";
    v.Resize(8, 99);
    PrintVector(v, "v");

    std::cout << "\n===== Resize smaller =====\n";
    v.Resize(4);
    PrintVector(v, "v");

    std::cout << "\n===== Emplace_Back =====\n";
    v.Emplace_Back(77);
    PrintVector(v, "v");

    std::cout << "\n===== Emplace at position =====\n";
    v.Emplace(2, 555);
    PrintVector(v, "v");

    std::cout << "\n===== Insert =====\n";
    v.Insert(1, 111);
    PrintVector(v, "v");

    std::cout << "\n===== Erase =====\n";
    v.Erase(3);
    PrintVector(v, "v");

    std::cout << "\n===== Pop_Back =====\n";
    v.Pop_Back();
    PrintVector(v, "v");

    std::cout << "\n===== Copy constructor =====\n";
    Vector<int> copyV(v);
    PrintVector(copyV, "copyV");

    std::cout << "\n===== Copy assignment =====\n";
    Vector<int> copyAssign;
    copyAssign = v;
    PrintVector(copyAssign, "copyAssign");

    std::cout << "\n===== Move constructor =====\n";
    Vector<int> movedV(std::move(copyV));
    PrintVector(movedV, "movedV");
    PrintVector(copyV, "copyV_after_move");

    std::cout << "\n===== Move assignment =====\n";
    Vector<int> movedAssign;
    movedAssign = std::move(copyAssign);
    PrintVector(movedAssign, "movedAssign");
    PrintVector(copyAssign, "copyAssign_after_move");

    std::cout << "\n===== Swap =====\n";
    Vector<int> a;
    a.Push_Back(1);
    a.Push_Back(2);

    Vector<int> b;
    b.Push_Back(100);
    b.Push_Back(200);
    b.Push_Back(300);

    PrintVector(a, "a_before");
    PrintVector(b, "b_before");

    a.Swap(b);

    PrintVector(a, "a_after");
    PrintVector(b, "b_after");

    std::cout << "\n===== Shrink_To_Fit =====\n";
    a.Reserve(20);
    PrintVector(a, "a_before_shrink");
    a.Shrink_To_Fit();
    PrintVector(a, "a_after_shrink");

    std::cout << "\n===== Max_Size =====\n";
    std::cout << "Max_Size = " << a.Max_Size() << '\n';

    std::cout << "\n===== Begin / End =====\n";
    std::cout << "Elements using Begin/End: ";
    for (auto it = a.Begin(); it != a.End(); ++it)
        std::cout << *it << ' ';
    std::cout << '\n';

    std::cout << "\n===== Append_Range =====\n";
    std::vector<int> extra1 = {7, 8, 9};
    a.Append_Range(extra1);
    PrintVector(a, "a");

    std::cout << "\n===== Insert_Range =====\n";
    std::vector<int> extra2 = {50, 60, 70};
    a.Insert_Range(2, extra2);
    PrintVector(a, "a");

    std::cout << "\n===== Clear =====\n";
    a.Clear();
    PrintVector(a, "a");
    std::cout << "Empty: " << a.Empty() << '\n';

    std::cout << "\n===== Exception test: At =====\n";
    try {
        std::cout << v.At(100) << '\n';
    } catch (const std::out_of_range& e) {
        std::cout << "Caught exception: " << e.what() << '\n';
    }

    std::cout << "\n===== Exception test: Pop_Back on empty =====\n";
    try {
        Vector<int> empty;
        empty.Pop_Back();
    } catch (const std::out_of_range& e) {
        std::cout << "Caught exception: " << e.what() << '\n';
    }

    std::cout << "\n===== String test =====\n";
    Vector<std::string> words;
    words.Push_Back("hello");
    words.Emplace_Back("world");
    words.Insert(1, "custom");
    PrintVector(words, "words");

    return 0;
}