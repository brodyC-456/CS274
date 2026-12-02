#include <iostream>
#include <format>
#include <algorithm>

class MyData {
    int *data;
    int size;
public:
    MyData(int size) : data{new int[size]}, size{size} { std::cout << std::format("=== CTOR: size {}\n", size); }
    ~MyData() { std::cout << "=== DTOR\n"; delete[] data; }
    MyData(const MyData& other) : data{new int[other.size]}, size{other.size} {
        std::copy(other.data, other.data + size, data);
        std::cout << std::format("=== COPY CTOR: size {}\n", size);
    }
    MyData& operator=(const MyData& other) {
        if (this == &other) return *this;
        delete this->data;
        data = new int[other.size];
        size = other.size;
        std::copy(other.data, other.data + size, data);
        std::cout << "=== COPY Assignment: size " << size << '\n';
        return *this;
    }

    int& at(int i) { return data[i]; }
};

void foo(MyData d)
{
    d.at(2) = 3;
}

int main()
{
    // SECTION I

    std::cout << "Creating d0\n";
    auto d0 = MyData(5);
    std::cout << "Calling foo(d0)\n";
    foo(d0);

    std::cout << std::format("d0.at(2) = {}\n", d0.at(2));

    // SECTION II

    
    d0.at(3) = 99;

    std::cout << "Creating d1\n";
    auto d1 = d0;

    std::cout << std::format("d0.at(3) = {}, d1.at(3) = {}\n", d0.at(3), d1.at(3));
    

    // SECTION III

    
    std::cout << "Creating d2\n";
    MyData d2(10);
    std::cout << "Assigning d2 = d0\n";
    d2 = d0;

    std::cout << std::format("d0.at(3) = {}, d2.at(3) = {}\n", d0.at(3), d2.at(3));

    std::cout << "Exiting\n";
    
}

// You assigned d.at(2) to be 3 in foo(). Yet when you print it in main(), it's 0. Why isn't it 3?
    // Since we didn't pass a reference to d0, its value was copied into the parameter so its copy was modified rather than itself.
// Why did we have to delete the data in this case?
    // We have to delete the data because the class we're assigning to could have a different size than the assigned class, so we need to delete the old data and make a new array with the right size