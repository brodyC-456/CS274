#include <iostream>
#include <memory>

class Foo {
    std::string id;
public:
    Foo(std::string id) : id{id} { std::cout << id << ": ctor\n"; }
    ~Foo() { std::cout << id << ": dtor\n"; }
    void bar() { std::cout << id << ": bar called\n"; }
};

void do_stuff_function(Foo *a)
{
    a->bar();
}

void do_stuff_function_2(std::unique_ptr<Foo>& a){
    a->bar();
}

void do_stuff_function_3(std::unique_ptr<Foo> a){
    a->bar();
}

int main()
{
    Foo *f = new Foo("f");
    std::unique_ptr<Foo> g = std::make_unique<Foo>("g");

    do_stuff_function(f);
    delete(f);

    do_stuff_function_3(std::move(g));
    do_stuff_function_2(g);
    

    

    std::cout << "All done\n";
}

// Question 1: We tried to copy the value of one unique pointer by assignment into another when we passed it into the function by its value, which is not allowed with unique pointers
// Question 2: G is destroyed when main exits, as that is when the unique pointer goes out of scope.
// Question 3: The unique pointer object automatically calls delete when it goes out of scope.
// Question 4: G is now deleted before main exits. I'm guessing this is because the unique pointer goes out of scope when g is moved, so it deletes g automatically
// Question 5: I'm guessing it crashes because after g moves ownership to the pointer a, g no longer owns the value, so getting a reference to g is invalid because g doesn't own anything.