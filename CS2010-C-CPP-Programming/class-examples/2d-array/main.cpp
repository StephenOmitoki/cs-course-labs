#include <iostream>
#include "dim2.hpp"



int main()
{
    int **arr;
    int N= 5;
    int M= 6;
    dim2(arr,N,M);
    for (int i=0; i< N; i++)
       for (int j=0;j < M; j++)
                arr[i][j] = i+j;

    free2(arr);
 
    display(arr,N,M);
    

    return 0;
}