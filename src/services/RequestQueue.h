#pragma once
#include <chrono>
#include <mutex>
#include <thread>
#include "ds/CircularQueue.h"
using namespace std;

class RequestQueue
{
private:
    CircularQueue<int> line;
    int lastTicket;
    mutex m;

public:
    RequestQueue()
    {
        lastTicket=0;
    }

    void lock()
    {
        m.lock();
        lastTicket++;
        int ticket=lastTicket;
        line.enqueue(ticket);
        bool myTurn=*line.peek()==ticket;
        m.unlock();

        while(!myTurn)
        {
            this_thread::sleep_for(chrono::milliseconds(1));
            m.lock();
            myTurn=*line.peek()==ticket;
            m.unlock();
        }
    }

    void unlock()
    {
        m.lock();
        line.dequeue();
        m.unlock();
    }
};
