#include "TestFramework.h"
#include "storage/RecordFile.h"
#include "storage/EventLog.h"
#include "storage/Database.h"

struct TestUser
{
    int id;
    int age;
};

void testRecordFile()
{
    cout<<"record file"<<endl;
    string path="test_records.bin";
    filesystem::remove(path);

    RecordFile<TestUser> file(path);
    file.open();
    for (int i=0; i<5; i++)
    {
        TestUser u={i, 20+i};
        file.add(u);
    }
    TestUser u;
    file.read(3, u);
    check(u.id==3 && u.age==23, "jump to record 3");
    u.age=50;
    file.update(3, u);

    RecordFile<TestUser> again(path);
    DynamicArray<TestUser> list;
    again.open();
    again.loadAll(list);
    check(list.size()==5, "all records are there after a restart");
    check(list[3].age==50 && list[4].age==24, "values are right after a restart");

    RecordFile<int> wrong(path);
    check(!wrong.open(), "wrong record size is refused");
    filesystem::remove(path);
    cout<<endl;
}

void testEventLog()
{
    cout<<"event log"<<endl;
    string path="test_events.log";
    filesystem::remove(path);

    EventLog log(path);
    log.add("GROUP_JOIN", 3, 7, "joined");
    log.add("NUDGE", 4, 7, "pay back");

    ifstream file(path);
    string first, second;
    getline(file, first);
    getline(file, second);
    file.close();
    check(first.find("|GROUP_JOIN|3|7|joined")!=string::npos, "first line is still there");
    check(second.find("|NUDGE|4|7|pay back")!=string::npos, "second line is added at the end");
    filesystem::remove(path);
    cout<<endl;
}

void testDatabase()
{
    cout<<"database"<<endl;
    filesystem::remove_all("test_data");
    filesystem::create_directory("test_data");

    Database a("test_data/");
    check(a.load() && a.users.size()==0, "starts empty");
    User u={1, "zainab", "salt", "hash", 4};
    a.userFile.add(u);
    a.config.nudgeLimit=2;
    a.configFile.update(0, a.config);

    Database b("test_data/");
    b.load();
    check(b.users.size()==1 && string(b.users[0].username)=="zainab", "user is there after a restart");
    check(b.config.nudgeLimit==2 && b.config.nudgeHours==24, "settings are there after a restart");
    filesystem::remove_all("test_data");
    cout<<endl;
}
