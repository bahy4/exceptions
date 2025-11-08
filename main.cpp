#include <iostream>
#include "math_exceptions.hpp"
#include "shared_ptr.hpp"
#include "from_string.hpp"
//#include <string>



/*class Test {
public:
    int value;
    
    Test(int v) : value(v) {
        std::cout << "Test object created with value: " << value << std::endl;
    }
    
    ~Test() {
        std::cout << "Test object destroyed with value: " << value << std::endl;
    }
    
    void print() {
        std::cout << "Value: " << value << std::endl;
    }
};*/

/*int divide(int x, int y) {
    if (y == 0) throw MathException("Division by zero overflow error");
    return x / y;
}*/

int main() {
    /*try {
        int result = divide(10, 0);
    } catch (const MathException& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }*/

    /*shared_ptr<Test> ptr1 = make_shared<Test>(42);
    std::cout << "Reference count after ptr1: " << ptr1.use_count() << std::endl;
    
    {
        shared_ptr<Test> ptr2 = ptr1;
        std::cout << "Reference count after ptr2: " << ptr1.use_count() << std::endl;
        
        ptr1->print();
        ptr2->print();
        
        ptr2->value = 100;
        ptr1->print(); 
    }
    

    std::cout << "Reference count after ptr2 destroyed: " << ptr1.use_count() << std::endl;*/
    
    std::string s1("123");
    int    a1 = from_string<int>   (s1); // a1 = 123
    double b1 = from_string<double>(s1); // b1 = 123.0
    std::string c1 = from_string<std::string>(s1); // c1 = "123"

    std::cout<<b1<<std::endl;

    std::string s2("12.3");
    int    a2 = from_string<int>   (s2); // исключение
    double b2 = from_string<double>(s2); // b2 = 12.3
    std::string c2 = from_string<std::string>(s2); // c2 = "12.3"

    std::cout<<b2<<std::endl;
    
    std::string s3("abc");
    int    a3 = from_string<int>   (s3); // исключение
    double b3 = from_string<double>(s3); // исключение
    std::string c3 = from_string<std::string>(s3); // c3 = "abc"

    
    return 0;
}