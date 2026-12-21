#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

enum state  {more,done};
using status_t = enum state;

struct rec_t {
private:
    string fname;
    string lname;
    int id;
    float quiz[4];
    float midterm;
    float final;
    char FinalGrade;  
};

using db_t = vector<rec_t>;

rec_t getRecord(istream &i, status_t &status) {
    rec_t t;
    status = more;
    if ( ! (i >> t.fname >> t.lname 
             >> t.id
             >> t.quiz[0] >> t.quiz[1] >> t.quiz[2] >> t.quiz[3]
             >> t.midterm
             >> t.final
             >> t.FinalGrade)
       )  status = done;
    return t;
}

float computeFinalAvg(db_t c) {
    float sum = 0;
    for (auto r : c) {
        sum += r.final;
    }
    return sum/c.size();
}

void printClassList(db_t c) {
   cout << "\n    DATABASE\n";
   for (auto t : c) 
     cout << " " <<  t.fname << " " << t.lname 
         << " " << t.id
         << " " << t.quiz[0] << " " << t.quiz[1] << " " << t.quiz[2] << " " << t.quiz[3]
         << " " << t.midterm
         << " " << t.final
         << " " << t.FinalGrade << '\n';
}

bool finalG(rec_t a, rec_t b) {
    return a.final > b.final;
}

int main()
{
    db_t classList;
    ifstream ifs;
    status_t status = more;
    ifs.open("database.db");
    while (status == more ) {
        auto r = getRecord(ifs,status);
        if (status == more ) {
            cout << '<' << r.fname << '>' << '\n';
            classList.push_back(r);
        }
    }
    cout << computeFinalAvg(classList) << '\n';
    printClassList(classList);    
    sort(classList.begin(),classList.begin()+2,finalG);
    printClassList(classList);

    return 0;
}