#include <iostream>
#include "storage/Database.h"
using namespace std;

int main()
{
    Database db("data/");
    if(!db.load())
    {
        return 1;
    }
    cout<<"Users: "<<db.users.size()<<endl;
    cout<<"Groups: "<<db.groups.size()<<endl;
    cout<<"Expenses: "<<db.expenses.size()<<endl;
    return 0;
}
