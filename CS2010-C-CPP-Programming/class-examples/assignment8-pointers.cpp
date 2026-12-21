#include <iostream>

const int MAX = 20;

int func(int *a, int N, int Num) {
    int count =0;
    for (int i=0; i< N; i++) {
           if ( a[i] == Num) count++;
           a[i] = Num - a[i];
    }
    return count;
}

int main()
{
    int arr[MAX];
    int i=0;
    int Num;
    int N;
    
    std::cout<<"How many values? ";
    std::cin >> N;
    while ( N <1 || N > MAX) {
        std::cout<< " N must be <=20 and >0\n";   
        std::cout<<"How many values? ";
        std::cin >> N;
    }
    for (  i=0; i < N; i++) {
        std::cout << " value " << i << ": ";
        std::cin >> arr[i];
    }
    std::cout<<"Enter an Integer? ";
    std::cin>> Num;
 
    int count = func(arr,N,Num);

    std::cout << "The number " << Num << " appeared " << count << " times in the array\n";
    std::cout << "modified array -> ";
    for (  i=0; i < N; i++) {
        std::cout <<  arr[i] << " ";
    }    
    return 0;
}