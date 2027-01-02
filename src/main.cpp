#include "server/Server.h"
#include <iostream>
#include "storage/Database.h"
#include "storage/DemoData.h"
using namespace std;

int main()
{
    Database db("data/");
    if(!db.load())
    {
        return 1;
    }
    if(db.users.isEmpty())
    {
        DemoData demo(db);
        demo.load("seed/");
    }
    Server server(db);
    if(!server.start(8080))
    {
        return 1;
    }
    return 0;
}
