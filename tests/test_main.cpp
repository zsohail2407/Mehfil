#include "TestFramework.h"

int failedChecks=0;

void check(bool condition, string name)
{
    if(condition)
    {
        cout<<"PASS "<<name<<endl;
    }
    else
    {
        cout<<"FAIL "<<name<<endl;
        failedChecks++;
    }
}

void testHeap();
void testMergeSort();
void testBloomFilter();
void testHashTable();
void testStack();
void testCircularQueue();
void testLinkedList();
void testCircularLinkedList();
void testHuffman();
void testRecordFile();
void testEventLog();
void testDatabase();
void testJson();
void testAuth();
void testGroups();
void testExpenses();
void testExpenseHistory();
void testSettleUp();
void testDebtGraph();
void testNudges();
void testChat();
void testAdmin();
void testSkipList();
void testCategoryTree();
void testHangouts();
void testDemoData();

int main()
{
    testHeap();
    testMergeSort();
    testBloomFilter();
    testHashTable();
    testStack();
    testCircularQueue();
    testLinkedList();
    testCircularLinkedList();
    testHuffman();
    testRecordFile();
    testEventLog();
    testDatabase();
    testJson();
    testAuth();
    testGroups();
    testExpenses();
    testExpenseHistory();
    testSettleUp();
    testDebtGraph();
    testNudges();
    testChat();
    testAdmin();
    testSkipList();
    testCategoryTree();
    testHangouts();
    testDemoData();
    cout<<endl<<"Failed checks: "<<failedChecks<<endl;
    if(failedChecks==0)
    {
        return 0;
    }
    return 1;
}
