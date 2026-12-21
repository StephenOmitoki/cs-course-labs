#include <iostream>

int main()
{
	int i;
	for(i=0;i<10; i++)
	    std::cout << i << "\n";
	    
    std::cout << "Enter an integer : ";
    int num;
    std::cin >> num;
    
    i =0;
    while(i <num){
        std::cout << i;
        i+=2;
        
    } std::cout << std::endl;
    
    if (num>10)
       std::cout << num
                 << " is greater than  "
                 << 10
                 << "\n";
    else
        std::cout << num
                  << " is less than "
                  << 10
                  << "\n";

return 0;
}