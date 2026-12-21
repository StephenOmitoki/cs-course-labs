#include <iostream>

int main()
{
    std::string name;
    std::cout << "Enter your name: ";
    std::getline(std::cin, name);
    
    name.append("@gmail.com");
    if (name.length() > 120) {
        std::cout << "Your name can't be over 120 characters";
    }
    
    else if(name.empty()){
        std::cout << "You didn't enter your name";
    }
    
    else {
        std::cout << "Hello " << name;
    }

std::cout << std::endl;
std::cout << name.at(0) << std::endl;

name.insert(3, "@");
std::cout << name ;
    return 0;
}