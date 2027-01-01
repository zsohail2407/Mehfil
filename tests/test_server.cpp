#include "TestFramework.h"
#include "utils/Json.h"
#include "services/AuthService.h"

void testJson()
{
    cout<<"json"<<endl;
    check(jsonText("chai")=="\"chai\"", "puts quotes around text");
    check(jsonText("say \"hi\"")=="\"say \\\"hi\\\"\"", "quotes inside text");
    check(jsonText("a\nb")=="\"a\\nb\"", "new line");
    cout<<endl;
}

void testAuth()
{
    cout<<"login"<<endl;
    filesystem::remove_all("test_data");
    filesystem::create_directory("test_data");
    Database db("test_data/");
    db.load();
    AuthService auth(db);

    check(auth.signup("zainab", "chai123", 1)=="", "sign up");
    check(auth.signup("zainab", "other123", 1)!="", "same username is refused");
    check(auth.login("zainab", "wrong123")=="", "wrong password is refused");
    string token=auth.login("zainab", "chai123");
    check(auth.getUser(token)!=nullptr, "log in");
    auth.logout(token);
    check(auth.getUser(token)==nullptr, "log out");

    Database again("test_data/");
    again.load();
    AuthService auth2(again);
    check(auth2.login("zainab", "chai123")!="", "can log in after a restart");
    filesystem::remove_all("test_data");
    cout<<endl;
}
