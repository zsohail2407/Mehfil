#include "TestFramework.h"
#include "utils/Json.h"
#include "services/AuthService.h"
#include "services/GroupService.h"
#include "services/ExpenseService.h"
#include "services/SettlementService.h"
#include "services/HangoutService.h"
#include "services/ChatService.h"
#include "services/AdminService.h"
#include "storage/DemoData.h"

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

void testGroups()
{
    cout<<"groups"<<endl;
    filesystem::remove_all("test_data");
    filesystem::create_directory("test_data");
    Database db("test_data/");
    db.load();
    GroupService groups(db);

    check(groups.create("hostel", 1)=="", "create a group");
    string code=groups.getGroup(1)->inviteCode;
    check(groups.join("wrong", 2)!="", "wrong code is refused");
    groups.join(code, 2);
    groups.join(code, 3);
    check(groups.getGroup(1)->memberCount==3, "join with the code");
    check(groups.join(code, 2)!="", "cannot join twice");
    groups.leave(1, 2);
    check(!groups.isMember(1, 2) && groups.isMember(1, 3), "leave");

    Database again("test_data/");
    again.load();
    GroupService groups2(again);
    check(groups2.getUserGroups(3).size()==1 && groups2.getUserGroups(2).size()==0, "groups are right after a restart");
    filesystem::remove_all("test_data");
    cout<<endl;
}

void testExpenses()
{
    cout<<"expenses"<<endl;
    BillSplitter splitter;
    Expense e={};
    DynamicArray<int> users;
    users.pushBack(1);
    users.pushBack(2);
    users.pushBack(3);
    splitter.splitEqual(e, 1000, users);
    check(e.shares[0]==334 && e.shares[1]==333 && e.shares[2]==333, "equal split with 1 paisa left over");

    BillItem pizza;
    pizza.price=2000;
    pizza.users.pushBack(1);
    pizza.users.pushBack(2);
    BillItem chai;
    chai.price=3000;
    chai.users.pushBack(2);
    DynamicArray<BillItem> items;
    items.pushBack(pizza);
    items.pushBack(chai);
    splitter.splitItems(e, items, 500);
    check(e.amount==5500, "total has tax and tip");
    check(e.shares[0]==1100 && e.shares[1]==4400, "each person pays for what they had");

    filesystem::remove_all("test_data");
    filesystem::create_directory("test_data");
    Database db("test_data/");
    db.load();
    GroupService groups(db);
    groups.create("hostel", 1);
    ExpenseService expenses(db, groups);
    Expense dinner={1, 1, 0, 1};
    check(expenses.splitEqual(dinner, 500, "1,7")!="", "someone outside the group is refused");
    filesystem::remove_all("test_data");
    cout<<endl;
}

void testExpenseHistory()
{
    cout<<"expense history"<<endl;
    filesystem::remove_all("test_data");
    filesystem::create_directory("test_data");
    Database db("test_data/");
    db.load();
    GroupService groups(db);
    groups.create("hostel", 1);
    ExpenseService expenses(db, groups);

    Expense chai={};
    chai.groupId=1;
    chai.payerId=1;
    string("chai").copy(chai.description, 59);
    expenses.splitEqual(chai, 500, "1");
    expenses.add(chai);
    check(expenses.isDuplicate(chai), "same expense again is a duplicate");

    Expense newChai=chai;
    expenses.splitEqual(newChai, 800, "1");
    check(expenses.edit(1, newChai, 1)=="", "edit");
    check(expenses.edit(1, newChai, 1)!="", "old version cannot be edited");
    DynamicArray<Expense> versions=expenses.getHistory(1);
    check(versions.size()==2 && versions[0].amount==800 && versions[1].amount==500, "history is newest first");

    ExpenseService again(db, groups);
    check(again.undo(1)=="", "undo after a restart");
    check(again.getGroupExpenses(1).size()==0, "undone expense is not in the list");
    check(again.undo(1)!="", "nothing left to undo");
    filesystem::remove_all("test_data");
    cout<<endl;
}

void testSettleUp()
{
    cout<<"settle up"<<endl;
    filesystem::remove_all("test_data");
    filesystem::create_directory("test_data");
    Database db("test_data/");
    db.load();
    GroupService groups(db);
    groups.create("hostel", 1);
    string code=groups.getGroup(1)->inviteCode;
    groups.join(code, 2);
    groups.join(code, 3);
    ExpenseService expenses(db, groups);
    SettlementService settlement(db, groups, expenses);

    Expense dinner={};
    dinner.groupId=1;
    dinner.payerId=1;
    string("dinner").copy(dinner.description, 59);
    expenses.splitEqual(dinner, 900, "1,2,3");
    expenses.add(dinner);
    check(settlement.getBalance(1, 1)==600 && settlement.getBalance(1, 2)==-300, "balances");
    check(settlement.getTransfers(1).size()==2, "2 payments needed");

    check(settlement.pay(2, 1, 1, 500)!="", "cannot pay more than you owe");
    settlement.pay(2, 1, 1, 300);
    check(settlement.getBalance(1, 2)==-300, "payment does not count until confirmed");
    check(settlement.confirm(1, 2)!="", "only the receiver can confirm");
    settlement.confirm(1, 1);
    check(settlement.getBalance(1, 2)==0 && settlement.getTransfers(1).size()==1, "confirmed payment clears the debt");
    filesystem::remove_all("test_data");
    cout<<endl;
}

void addTestExpense(ExpenseService& expenses, int groupId, int payer, int total, string present)
{
    Expense e={};
    e.groupId=groupId;
    e.payerId=payer;
    string("test").copy(e.description, 59);
    expenses.splitEqual(e, total, present);
    expenses.add(e);
}

void testDebtGraph()
{
    cout<<"debt cycles and groups"<<endl;
    DebtGraph debts;
    debts.addDebt(1, 2, 500);
    debts.addDebt(2, 3, 300);
    debts.addDebt(3, 1, 400);
    DynamicArray<Cycle> cycles=debts.cancelCycles();
    check(cycles.size()==1 && cycles[0].amount==300, "cycle is cancelled");
    check(debts.getUserDebts(1).size()==2 && debts.getUserDebts(2).size()==1, "smaller debts are left");

    filesystem::remove_all("test_data");
    filesystem::create_directory("test_data");
    Database db("test_data/");
    db.load();
    GroupService groups(db);
    groups.create("hostel", 1);
    groups.create("uni", 1);
    groups.join(groups.getGroup(1)->inviteCode, 2);
    groups.join(groups.getGroup(2)->inviteCode, 2);
    ExpenseService expenses(db, groups);
    SettlementService settlement(db, groups, expenses);
    addTestExpense(expenses, 1, 1, 500, "2");
    addTestExpense(expenses, 2, 2, 200, "1");

    DynamicArray<Transfer> all=settlement.getAllDebts(2);
    check(all.size()==1 && all[0].amount==300, "2 groups become 1 payment");
    settlement.pay(2, 1, -1, 300);
    settlement.confirm(1, 1);
    check(settlement.getBalance(1, 2)==0 && settlement.getBalance(2, 2)==0, "paying once clears both groups");
    filesystem::remove_all("test_data");
    cout<<endl;
}

void testNudges()
{
    cout<<"nudges and updates"<<endl;
    filesystem::remove_all("test_data");
    filesystem::create_directory("test_data");
    Database db("test_data/");
    db.load();
    GroupService groups(db);
    groups.create("hostel", 1);
    groups.join(groups.getGroup(1)->inviteCode, 2);
    ExpenseService expenses(db, groups);
    SettlementService settlement(db, groups, expenses);

    long long version=db.updates.getVersion(1);
    check(settlement.nudge(1, 2)!="", "cannot nudge someone who owes nothing");
    addTestExpense(expenses, 1, 1, 500, "2");
    check(db.updates.getVersion(1)==version+1, "new expense changes the version");
    for(int i=0;i<5;i++)
    {
        settlement.nudge(1, 2);
    }
    check(settlement.getNudgesLeft(1)==0 && settlement.getHoursToWait(1)==24, "5 nudges then wait 24 hours");
    check(settlement.getNudges(2).size()==5, "the other person sees them");
    filesystem::remove_all("test_data");
    cout<<endl;
}

void testChat()
{
    cout<<"chat and archive"<<endl;
    filesystem::remove_all("test_data");
    filesystem::create_directory("test_data");
    Database db("test_data/");
    db.load();
    AuthService auth(db);
    auth.signup("zainab", "chai123", 1);
    GroupService groups(db);
    groups.create("hostel", 1);
    ChatService chat(db, groups);

    check(chat.send(1, 1, 0, "  ")!="", "empty message is refused");
    check(chat.send(2, 1, 0, "hi")!="", "only members can send");
    chat.send(1, 1, 0, "old message");
    chat.send(1, 1, 0, "new message");
    check(chat.getMessages(1, 1).size()==1, "only messages after the last one");

    db.chats[0].time=1000;
    check(chat.archiveOld()==1 && db.chats.size()==1, "old message is moved");
    string text;
    int originalBytes, compressedBytes;
    db.archive.read(Archive::CHAT, 1, text, originalBytes, compressedBytes);
    check(text=="1000|zainab|old message\n", "archive is read back");

    Database again("test_data/");
    again.load();
    check(again.chats.size()==1 && again.chats[0].id==2, "chat is right after a restart");
    filesystem::remove_all("test_data");
    cout<<endl;
}

void testAdmin()
{
    cout<<"admin"<<endl;
    filesystem::remove_all("test_data");
    filesystem::create_directory("test_data");
    Database db("test_data/");
    db.load();
    AdminService noKey(db, "test_data/keys.txt");
    check(!noKey.isAdmin(""), "no key file means nobody is admin");

    ofstream file("test_data/keys.txt");
    file<<"GOOGLE_MAP_ID=abc\nADMIN_KEY=biryani\n";
    file.close();
    AdminService admin(db, "test_data/keys.txt");
    check(admin.isAdmin("biryani") && !admin.isAdmin("pulao"), "admin key");

    check(admin.change("nudgeLimit", "2")=="", "change a setting");
    check(admin.change("lockMode", "3")!="" && admin.change("lockMode", "abc")!="", "wrong values are refused");
    Database again("test_data/");
    again.load();
    check(again.config.nudgeLimit==2, "setting is there after a restart");
    filesystem::remove_all("test_data");
    cout<<endl;
}

void testHangouts()
{
    cout<<"hangouts"<<endl;
    filesystem::remove_all("test_data");
    filesystem::create_directory("test_data");
    Database db("test_data/");
    db.load();
    GroupService groups(db);
    groups.create("hostel", 1);
    groups.join(groups.getGroup(1)->inviteCode, 2);
    groups.join(groups.getGroup(1)->inviteCode, 3);
    ExpenseService expenses(db, groups);
    SettlementService settlement(db, groups, expenses);
    HangoutService hangouts(db, groups, expenses);

    check(readDate("2026-02-31")==-1 && readDate("hello")==-1, "wrong dates are refused");
    hangouts.create(1, 1, 7, readDate("2026-03-10"), "1,2", true);
    hangouts.create(1, 1, 7, readDate("2026-01-05"), "1,2,3", true);
    DynamicArray<Hangout> all=hangouts.getTimeline(1, 0, LAST_DATE);
    check(all.size()==2 && all[0].id==2, "timeline is in order of date");
    check(hangouts.getTreatTurn(1)==3, "next person's turn to treat");

    hangouts.checkIn(1, 2);
    check(hangouts.checkIn(1, 3)!="", "only people who came can check in");
    HangoutService again(db, groups, expenses);
    check(again.isHome(1, 2) && !again.isHome(1, 1), "reached home is there after a restart");

    Wrapped w=hangouts.getWrapped(1, 1, readDate("2026-01-01"), readDate("2026-12-31"));
    check(w.hangoutCount==2 && w.favouritePlace==7 && w.mostFrequentFriend==2, "wrapped");

    addTestExpense(expenses, 1, 1, 500, "2");
    check(settlement.getBalances(1, time(0)-DAY)[0].amount==0, "balances before the expense");
    filesystem::remove_all("test_data");
    cout<<endl;
}

void testDemoData()
{
    cout<<"demo data"<<endl;
    filesystem::remove_all("test_data");
    filesystem::create_directory("test_data");
    Database db("test_data/");
    db.load();
    DemoData demo(db);
    demo.load("seed/");

    Database again("test_data/");
    again.load();
    GroupService groups(again);
    ExpenseService expenses(again, groups);
    SettlementService settlement(again, groups, expenses);
    check(again.users.size()==5 && again.groups.size()==3, "users and groups");
    check(again.hangouts.size()==4 && again.expenses.size()==12 && again.payments.size()==2, "hangouts, bills and payments");
    check(settlement.getCycles(3).size()==1, "debt cycle for the demo");
    filesystem::remove_all("test_data");
    cout<<endl;
}
