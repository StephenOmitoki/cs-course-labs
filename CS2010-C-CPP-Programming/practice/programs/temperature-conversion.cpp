#include <iostream>

int main(){
    double temp;
    char unit;
    
    std::cout << "****Temeperature conversion*** \n";
    std::cout << "F = Fahrenheit\n";
    std::cout << "C = Celsius\n";
    std::cout << "What unit would you like to convert to: ";
    std::cin >> unit;
    
    
    if(unit == 'F' || unit == 'f'){
        std::cout << "Enter the temperature in Celsius: ";
        std::cin >> temp;
        
        temp = (1.8 * temp) + 32.0;
        std::cout << "Temeperature is: " << temp <<"F\n";
    }
    
    else if (unit == 'C' || unit == 'c'){
        std::cout << "Enter the temperature in Fahrenheit: ";
        std::cin >> temp;
        
        temp = (temp - 32) / 1.8;
        std::cout << "Temperature is: " << temp << "C\n";
    }
    else {
        std::cout << "Please enter in only C or F\n";
    }
    
    
    
    std::cout << "****************************************";
    
    
    return 0;
}



















// #include <iostream>


// int students(int& s) {

// 	s += 20;
// 	s++;
// 	s--;
	


// 	return s;
// }

// void printStudent(int& s) {
// 	std::cout << "student = " << s << " ";
// }

// int main() {

// int temp;
// bool sunny = true;

// std::cout << "Enter the temperature: ";

// std:: cin >> temp;

// if (temp <= 0 || temp >= 30){
//     std::cout << "The temperature is bad!\n";
// }

// else {
//     std::cout << "The temperature is good!\n";
// }

// if (sunny){
    
//     std::cout << "It's sunny outside\n";
    
// }

// else {
//     std::cout << "It's cloudy outside\n";
// }














// // 	int s = 0;

// // 	students(s);
// // 	printStudent(s);
	
// // 	bool hungry = false;
// // 	hungry ? std::cout << "You are hungry" : std::cout << "You are full";


// 	return 0;
// }