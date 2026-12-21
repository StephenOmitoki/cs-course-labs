#include <iostream>

int Health = 100;

void takeDamage(int damage, bool isMagical){
    Health -= isMagical ? damage *2 : damage;
    std::cout << Health;
    
    
    
}

int main(){
    
    takeDamage(50.0, true);
    
    
    return 0;
}





























































// #include <iostream>


// int main(){

//     int rows;
//     int columns;
//     char symbol;

//     std::cout << "How many rows do you want?: ";
//     std::cin >> rows;

//     std::cout << "How many columns do you want?: ";
//     std::cin >> columns;

//     std::cout << "Enter symbol: ";
//     std::cin >> symbol;



//     for (auto i = 0; i <= rows; i ++){
//         for (auto j = 0; j <= columns; j++){
//             std::cout << symbol ;
//         }
//         std::cout << '\n';
//     }
//     return 0;
// }







































// #include <iostream>

// int main(){


//     int number;

//     do{
//         std::cout << "Enter a positive #: ";
//         std::cin >> number;
//     }

//     while(number < 0);

//     std::cout << "The # is: " << number;

//     return 0;
// }






































// // #include <iostream>

// // int main(){

// //     std::string name;

// //     while(1 == 1){
// //         std::cout << "HELP";
// //         //std::getline(std::cin, name);
// //     }

// //     std::cout << "Hello " << name;

// //     return 0;
// // }