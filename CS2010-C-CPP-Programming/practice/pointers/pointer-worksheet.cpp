#include <iostream>
#include <vector>

using namespace std;

const int n = 5;
const int MAX = 2*n+1;

// Question 5

int *PPsearch(int *a, int v) {
    
  int *p = a+n;
  p++;
  for (int i=2; i <= MAX; i++) {
      if( *p  == v) return p;
      (p > a+n)? p -= i : p +=i;
  }
  return (int*)0;
}


int main()
{
//  Question 1

using VEC = vector<int>;
using MATRIX = vector<VEC>;

MATRIX M(3,VEC(4,0));

// Question 2 
  {
    int a[10] = {1,2,3};
    for (auto i =2; i >=0; i--)
       cout << *(a+i) << " ";
       
    int b[] = {1,2,3};
    int n = sizeof(b)/sizeof( b[0]) ;
    for (int i =n-1; i >=0; i--) 
      cout << b[i] << " ";
    cout << "\nend of Q2\n";
  }
//  Question 3 
/*
    a is and array of 10 pointer to ints
    f is a function that takes an int and returns a pointer to an int
    f is an array of 10 pointers to functions that take an int and return an int
    a is an array of 10 pointers to an arays of 10 ints.
    p is a reference to a pointer to an int.
*/

// Question 4
  {
      int a[MAX];
      for (int i=0; i <MAX; i++)
            a[i] = i;
    {
      int *p = a+n;
      cout << *p << " ";
      for (int i = 1; i <= n; i++)
          cout << *(p+i) << " " << *(p-i) << " ";
      cout << '\n';
    }
//or    
    {
      int *p = a+n;
      cout << *p << " ";
      p++;
      for (int i=2; i <= MAX; i++) {
          cout << *p << " ";
          (p > a+n)? p -= i : p +=i;
      }
    }
    cout << "\nend of Q4\n";      
  }
// Question 5 - see top of file for PPsearch() code   
  {
      int a[MAX];
      for (int i=0; i <MAX; i++)
            a[i] = i;  
      int *p;
      if ( (p= PPsearch(a,4))) cout << "value " << *p << " found";
                  else cout << "value not found!";
    cout << "\nend of Q4\n"; 
  }       
  return 0;
}