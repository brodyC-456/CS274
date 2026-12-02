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
    MyData(MyData&& other) noexcept: data{new int[other.size]}, size{other.size} {
        other.data = nullptr;
        other.size = 0;
        std::cout << std::format("=== MOVE CTOR: size {}\n", size);
    }

    MyData& operator=(MyData&& other) noexcept {
        if (this == &other) return *this;
        delete data;
        data = other.data;
        size = other.size;
        other.data = nullptr;
        other.size = 0;
        std::cout << "=== MOVE assignment: size " << size << '\n';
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

    d0.at(3) = 999;
    std::cout << std::format("d0.at(3) = {}\n", d0.at(3));

    std::cout << "Creating d1\n";
    auto d1 = std::move(d0);

    std::cout << std::format("d1.at(3) = {}\n", d1.at(3));

    // SECTION II

    
    std::cout << "Creating d2\n";
    auto d2 = MyData(5);

    // Move assignment
    d2 = std::move(d1);

    std::cout << std::format("d2.at(3) = {}\n", d2.at(3));
    

    std::cout << "Exiting\n";
}


