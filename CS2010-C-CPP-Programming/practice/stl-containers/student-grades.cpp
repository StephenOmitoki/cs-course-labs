#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;
    
    vector<pair<string, int>> students;
    for ( int i = 0; i < n; i++){
        string name;
        int grade;
        cout << "Enter name and grade: ";
        cin >> name >> grade;
        students.push_back({name, grade});
    }
    
    cout << "\nStudents Grade: \n";
    for (const auto &student : students){
        cout << student.first << ": " << student.second << endl;
    }
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
/*	string S = "sawwme";
	vector <int> V;



	for (int i = 0; i < S.length(); ++i ) {
		if (S[i] == S[S.length() - 1 - i]) {
		V.push_back(1);
		}
		else {
			V.push_back(0);

		}
	}

	for (auto &i : V) {
		cout << i;
	}*/
	
	
	return 0;
}