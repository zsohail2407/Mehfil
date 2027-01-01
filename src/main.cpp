#include "server/Server.h"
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
    Server server(db);
    if(!server.start(8080))
    {
        return 1;
    }
    return 0;
}
