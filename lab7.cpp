#include "lab7.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <queue>
#include <math.h>

using namespace std;

void Scheduler::execute()
{
    for (int i = 0; i < schedulongPoliceis.size(); i++)
    {
        clearTables();
        if (schedulongPoliceis[i].first == 1)
        {
            FCFS();
            if (type == "trace")
                trace(1, -1);
            else
                stats(1, -1);
        }
        else if (schedulongPoliceis[i].first == 2)
        {
            RR(schedulongPoliceis[i].second);
            if (type == "trace")
                trace(2, schedulongPoliceis[i].second);
            else
                stats(2, schedulongPoliceis[i].second);
        }
        else if (schedulongPoliceis[i].first == 3)
        {
            SPN();
            if (type == "trace")
                trace(3, -1);
            else
                stats(3, -1);
        }
        else if (schedulongPoliceis[i].first == 4)
        {
            SRT();
            if (type == "trace")
                trace(4, -1);
            else
                stats(4, -1);
        }
        else if (schedulongPoliceis[i].first == 5)
        {
            HRRN();
            if (type == "trace")
                trace(5, -1);
            else
                stats(5, -1);
        }
        else if (schedulongPoliceis[i].first == 6)
        {
            FB1();
            if (type == "trace")
                trace(6, -1);
            else
                stats(6, -1);
        }
        else if (schedulongPoliceis[i].first == 7)
        {
            FB2i();
            if (type == "trace")
                trace(7, -1);
            else
                stats(7, -1);
        }
        else if (schedulongPoliceis[i].first == 8)
        {
            AGE(schedulongPoliceis[i].second);
            if (type == "trace")
                trace(8, -1);
        }
    }
}
void Scheduler::trace(int policy, int argument)
{
    if (policy == 1)
    {
        cout << "FCFS  ";
        printHeader();
        cout << '\n';
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 2)
    {
        if (argument > 10)
            cout << "RR-" << argument << " ";
        else
            cout << "RR-" << argument << "  ";
        printHeader();
        cout << '\n';
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 3)
    {
        cout << "SPN   ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 4)
    {
        cout << "SRT   ";
        printHeader();
        cout << '\n';
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 5)
    {
        cout << "HRRN  ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 6)
    {
        cout << "FB-1  ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 7)
    {
        cout << "FB-2i ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 8)
    {
        cout << "Aging ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
}
void Scheduler::stats(int policy, int argument)
{
    if (policy == 1)
    {
        cout << "FCFS" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 2)
    {
        cout << "RR-" << argument << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 3)
    {
        cout << "SPN" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 4)
    {
        cout << "SRT" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 5)
    {
        cout << "HRRN" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 6)
    {
        cout << "FB-1" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 7)
    {
        cout << "FB-2i" << endl;
        printStats();
        cout << '\n';
    }
}
void Scheduler::FCFS()
{
    int time = 0; // current time were at
    int finished = 0; // not used anymore but left it
    processorBusy = false; // cpu free at start

    while (time < maxSeconds)
    {
        // put new processes that arrived now into queue
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].arrivalTime == time)
            {
                readyQueue.push(processes[i]); // add to ready list
            }
        }

        // if cpu is free and theres something waiting pick next
        if (!processorBusy && !readyQueue.empty())
        {
            currentProcess = readyQueue.front(); // take first one
            readyQueue.pop();
            processorBusy = true; // now cpu busy
        }

        // show dots for processes that are waiting right now
        queue<Process> temp = readyQueue;
        while (!temp.empty())
        {
            int pid = temp.front().id;
            *(processesPrintingArray + pid * maxSeconds + time) = '.'; // waiting mark
            temp.pop();
        }

        // run the current process if we have one
        if (processorBusy)
        {
            int pid = currentProcess.id;
            *(processesPrintingArray + pid * maxSeconds + time) = '*'; // running mark
            currentProcess.remainingTime--; // use one second of its time

            if (currentProcess.remainingTime == 0) // done?
            {
                processes[pid].finishTime = time + 1; // finishes at next tick
                processes[pid].turnAroundTime =
                    processes[pid].finishTime - processes[pid].arrivalTime; // total time from arrive to finish
                processes[pid].NormTurnTime =
                    processes[pid].turnAroundTime / processes[pid].serveTime; // normalized thing
                processorBusy = false; // cpu free again
            }
        }

        time++; // go to next second
    }
}

void Scheduler::RR(int quantum)
{
    queue<int> readyQueueIdx; // queue with process indexes
    int currentProcessIdx = -1; // no process running at start
    int currentQuantum = 0; // how much time left for current one

    for (int currentTime = 0; currentTime < maxSeconds; currentTime++)
    {
        // add new processes that just arrived
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].arrivalTime == currentTime)
            {
                readyQueueIdx.push(i); // put index in queue
            }
        }

        // check if current process finished or quantum over
        if (currentProcessIdx != -1)
        {
            if (processes[currentProcessIdx].remainingTime == 0) // it finished last tick
            {
                processes[currentProcessIdx].finishTime = currentTime; // done now
                processes[currentProcessIdx].turnAroundTime = processes[currentProcessIdx].finishTime - processes[currentProcessIdx].arrivalTime;
                processes[currentProcessIdx].NormTurnTime = (float)processes[currentProcessIdx].turnAroundTime / processes[currentProcessIdx].serveTime;
                currentProcessIdx = -1; // cpu free
            }
            else if (currentQuantum == 0) // time slice used up
            {
                readyQueueIdx.push(currentProcessIdx); // back to queue
                currentProcessIdx = -1;
            }
        }

        // if nothing running and queue has stuff pick next
        if (currentProcessIdx == -1 && !readyQueueIdx.empty())
        {
            currentProcessIdx = readyQueueIdx.front();
            readyQueueIdx.pop();
            currentQuantum = quantum; // reset the slice
        }

        // run the process if we have one
        if (currentProcessIdx != -1)
        {
            *(processesPrintingArray + currentProcessIdx * maxSeconds + currentTime) = '*'; // show running
            processes[currentProcessIdx].remainingTime--; // spend one second
            currentQuantum--; // one less in slice

            // if it just finished now but not last sim second
            if (processes[currentProcessIdx].remainingTime == 0 && currentTime + 1 <= maxSeconds) {
                processes[currentProcessIdx].finishTime = currentTime + 1;
                processes[currentProcessIdx].turnAroundTime = processes[currentProcessIdx].finishTime - processes[currentProcessIdx].arrivalTime;
                processes[currentProcessIdx].NormTurnTime = (float)processes[currentProcessIdx].turnAroundTime / processes[currentProcessIdx].serveTime;
            }
        }

        // put dots for all waiting in ready queue
        queue<int> tempQueue = readyQueueIdx;
        while (!tempQueue.empty())
        {
            int idx = tempQueue.front();
            tempQueue.pop();
            *(processesPrintingArray + idx * maxSeconds + currentTime) = '.'; // waiting mark
        }
    }
}


void Scheduler::SPN()
{
    int time = 0; // start time
    processorBusy = false; // cpu not busy yet

    while (time < maxSeconds)
    {
        // add processes that arrive at this time
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].arrivalTime == time)
            {
                // negative serve time so shortest is on top
                readyPriorityQueue.push(
                    make_pair(-processes[i].serveTime, processes[i].id));
            }
        }

        // if cpu free and have waiting processes pick shortest one
        if (!processorBusy && !readyPriorityQueue.empty())
        {
            int pid = readyPriorityQueue.top().second;
            readyPriorityQueue.pop();
            currentProcess = processes[pid]; // load it
            processorBusy = true;
        }

        // mark all waiting processes with dot
        priority_queue<pair<float, int>> temp = readyPriorityQueue;
        while (!temp.empty())
        {
            int pid = temp.top().second;
            *(processesPrintingArray + pid * maxSeconds + time) = '.'; // waiting
            temp.pop();
        }

        // run current process if there is one
        if (processorBusy)
        {
            int pid = currentProcess.id;
            *(processesPrintingArray + pid * maxSeconds + time) = '*'; // show running
            currentProcess.remainingTime--; // one second less

            if (currentProcess.remainingTime == 0) // finished?
            {
                processes[pid].finishTime = time + 1; // ends next tick
                processes[pid].turnAroundTime =
                    processes[pid].finishTime - processes[pid].arrivalTime;
                processes[pid].NormTurnTime =
                    processes[pid].turnAroundTime / processes[pid].serveTime; // calc norm
                processorBusy = false; // free cpu now
            }
        }

        time++; // next second
    }
}

void Scheduler::SRT()
{
    int time = 0; // current time
    int currentPID = -1; // no process running yet
    vector<int> readyList; // list of waiting process ids

    while (time < maxSeconds)
    {
        // add new arrivals to ready list
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].arrivalTime == time)
            {
                readyList.push_back(i);
            }
        }

        // every time we pick the one with shortest remaining time
        int bestPID = currentPID;
        for (int pid : readyList)
        {
            if (bestPID == -1 ||
                processes[pid].remainingTime < processes[bestPID].remainingTime ||
                (processes[pid].remainingTime == processes[bestPID].remainingTime &&
                 (processes[pid].arrivalTime < processes[bestPID].arrivalTime ||
                  (processes[pid].arrivalTime == processes[bestPID].arrivalTime &&
                   pid < bestPID))))
            {
                bestPID = pid; // this one is better
            }
        }

        // if we need to switch process (preempt)
        if (bestPID != currentPID)
        {
            if (currentPID != -1)
                readyList.push_back(currentPID); // put old one back to waiting
            // remove the new best from ready list
            for (auto it = readyList.begin(); it != readyList.end(); ++it)
            {
                if (*it == bestPID)
                {
                    readyList.erase(it); // take it out
                    break;
                }
            }
            currentPID = bestPID; // now running this one
        }

        // mark all waiting processes with dot
        for (int pid : readyList)
        {
            *(processesPrintingArray + pid * maxSeconds + time) = '.'; // waiting here
        }

        // run the current process if we have one
        if (currentPID != -1)
        {
            *(processesPrintingArray + currentPID * maxSeconds + time) = '*'; // show its running
            processes[currentPID].remainingTime--; // use up one second

            if (processes[currentPID].remainingTime == 0) // finished now
            {
                processes[currentPID].finishTime = time + 1; // ends at next tick
                processes[currentPID].turnAroundTime =
                    processes[currentPID].finishTime -
                    processes[currentPID].arrivalTime; // total time
                processes[currentPID].NormTurnTime =
                    processes[currentPID].turnAroundTime /
                    processes[currentPID].serveTime; // normalized turn around
                currentPID = -1; // nothing running anymore
            }
        }

        time++; // go to next time unit
    }
}

void Scheduler::HRRN()
{
    int time = 0; // starting time
    int currentPID = -1; // nothing running
    processorBusy = false; // cpu free
    vector<int> readyList; // waiting processes ids

    while (time < maxSeconds)
    {
        // add processes that arrive now
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].arrivalTime == time)
            {
                readyList.push_back(i); // put in ready
            }
        }

        // if cpu is free and have waiting stuff pick the one with highest response ratio
        if (!processorBusy && !readyList.empty())
        {
            float bestRR = -1.0f; // lowest possible
            int bestPID = -1;
            int bestIndex = -1;
            for (int i = 0; i < (int)readyList.size(); i++)
            {
                int pid = readyList[i];
                float waiting = time - processes[pid].arrivalTime; // how long it waited
                float rr =
                    (waiting + processes[pid].serveTime) /
                    (float)processes[pid].serveTime; // response ratio calc
                if (rr > bestRR ||
                    (fabs(rr - bestRR) < 1e-6 && // almost same ratio
                     (processes[pid].arrivalTime < processes[bestPID].arrivalTime ||
                      (processes[pid].arrivalTime == processes[bestPID].arrivalTime &&
                       pid < bestPID)))) // tie breakers
                {
                    bestRR = rr;
                    bestPID = pid;
                    bestIndex = i; // remember position
                }
            }
            currentPID = bestPID; // run this one
            readyList.erase(readyList.begin() + bestIndex); // remove from waiting
            processorBusy = true;
        }

        // mark all waiting with dot
        for (int pid : readyList)
        {
            *(processesPrintingArray + pid * maxSeconds + time) = '.'; // show waiting
        }

        // execute if we have a process
        if (processorBusy)
        {
            *(processesPrintingArray + currentPID * maxSeconds + time) = '*'; // running mark
            processes[currentPID].remainingTime--; // one second less to do

            if (processes[currentPID].remainingTime == 0) // finished
            {
                processes[currentPID].finishTime = time + 1; // ends next tick
                processes[currentPID].turnAroundTime =
                    processes[currentPID].finishTime -
                    processes[currentPID].arrivalTime; // total time spent
                processes[currentPID].NormTurnTime =
                    processes[currentPID].turnAroundTime /
                    processes[currentPID].serveTime; // normalized value
                processorBusy = false;
                currentPID = -1; // cpu free again
            }
        }

        time++; // next time unit
    }
}

void Scheduler::FB1()
{
    int simTime = 0; // time counter
    vector<queue<int>> priorityQueues(maxSeconds); // one queue per priority lvl
    int prevRunner = -1; // who got cpu last time unit

    while (simTime < maxSeconds)
    {
        // arriving processes go to highest priority queue
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].arrivalTime == simTime)
            {
                processes[i].FBLevel = 0;
                priorityQueues[0].push(i);
            }
        }

        int thisRunner = -1; // who runs this tick
        
        // prefer someone different than last runner
        for (int level = 0; level < maxSeconds; level++)
        {
            if (!priorityQueues[level].empty())
            {
                int cand = priorityQueues[level].front();
                if (cand != prevRunner)
                {
                    thisRunner = cand;
                    priorityQueues[level].pop();
                    break;
                }
            }
        }

        // if no alternative found just take whoever is first
        if (thisRunner == -1)
        {
            for (int level = 0; level < maxSeconds; level++)
            {
                if (!priorityQueues[level].empty())
                {
                    thisRunner = priorityQueues[level].front();
                    priorityQueues[level].pop();
                    break;
                }
            }
        }

        // run the selected process
        if (thisRunner != -1)
        {
            processesPrintingArray[thisRunner * maxSeconds + simTime] = '*';
            processes[thisRunner].remainingTime--;

            if (processes[thisRunner].remainingTime == 0)
            {
                processes[thisRunner].finishTime = simTime + 1;
                processes[thisRunner].turnAroundTime =
                    processes[thisRunner].finishTime - processes[thisRunner].arrivalTime;
                processes[thisRunner].NormTurnTime =
                    (float)processes[thisRunner].turnAroundTime /
                    processes[thisRunner].serveTime;
                
                prevRunner = -1;
            }
            else
            {
                int lowerPrio = processes[thisRunner].FBLevel + 1;
                if (lowerPrio >= maxSeconds) lowerPrio = maxSeconds - 1;
                
                processes[thisRunner].FBLevel = lowerPrio;
                priorityQueues[lowerPrio].push(thisRunner);
                
                prevRunner = thisRunner;
            }
        }
        else
        {
            prevRunner = -1;
        }

        // put dots for everyone waiting in any queue
        for (int level = 0; level < maxSeconds; level++)
        {
            if (priorityQueues[level].empty()) continue;
            
            queue<int> copyQ = priorityQueues[level];
            while (!copyQ.empty())
            {
                int procId = copyQ.front();
                copyQ.pop();
                
                if (procId != thisRunner)
                {
                    if (procId >= 0 && procId < numberOfProcesses)
                        processesPrintingArray[procId * maxSeconds + simTime] = '.';
                }
            }
        }

        simTime++;
    }
}


void Scheduler::FB2i()
{
    int time = 0; // current time
    vector<queue<int>> queues(100); // 100 levels of queues
    int running = -1; // current running process id or -1
    int quantumLeft = 0; // how much time left in current quantum

    while (time < maxSeconds)
    {
        // new processes arriving now go to level 0
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].arrivalTime == time)
            {
                processes[i].FBLevel = 0; // start at top priority
                queues[0].push(i);
            }
        }

        // check if current running process finished or quantum expired
        if (running != -1)
        {
            if (processes[running].remainingTime == 0) // it just finished last tick
            {
                processes[running].finishTime = time;
                running = -1;
                quantumLeft = 0;
            }
            else if (quantumLeft == 0) // time slice used up
            {
                bool someoneWaiting = false;
                for (int lvl = 0; lvl < 100; lvl++)
                {
                    if (!queues[lvl].empty())
                    {
                        someoneWaiting = true;
                        break;
                    }
                }
                if (someoneWaiting) // only demote if others are waiting
                {
                    int nextLevel = processes[running].FBLevel + 1;
                    if (nextLevel > 99) nextLevel = 99; // cap at lowest
                    processes[running].FBLevel = nextLevel;
                    queues[nextLevel].push(running); // move to lower priority
                    running = -1;
                }
                else
                {
                    // no one else so give it another quantum at same level
                    quantumLeft = 1 << processes[running].FBLevel;
                }
            }
        }

        // if nothing running try to pick from highest level
        if (running == -1)
        {
            for (int lvl = 0; lvl < 100; lvl++)
            {
                if (!queues[lvl].empty())
                {
                    running = queues[lvl].front();
                    queues[lvl].pop();
                    quantumLeft = 1 << processes[running].FBLevel; // 2^level quantum
                    break;
                }
            }
        }

        // mark all waiting processes in all queues with dot (except running one)
        for (int lvl = 0; lvl < 100; lvl++)
        {
            queue<int> temp = queues[lvl];
            while (!temp.empty())
            {
                int pid = temp.front();
                temp.pop();
                if (pid != running)
                    processesPrintingArray[pid * maxSeconds + time] = '.'; // waiting mark
            }
        }

        // execute the running process if we have one
        if (running != -1)
        {
            processesPrintingArray[running * maxSeconds + time] = '*'; // show running
            processes[running].remainingTime--; // spend one unit
            quantumLeft--; // one less in quantum

            // if it finishes right now set finish time for next tick
            if (processes[running].remainingTime == 0)
            {
                processes[running].finishTime = time + 1;
                processes[running].turnAroundTime = processes[running].finishTime - processes[running].arrivalTime;
                processes[running].NormTurnTime = (float)processes[running].turnAroundTime / processes[running].serveTime;
            }
        }

        time++; // advance time
    }
}

void Scheduler::AGE(int quantum)
{
    vector<int> readyList; // holds indexes of waiting processes
    int runningProc = -1; // current running one or -1

    for (int curTime = 0; curTime < maxSeconds; curTime++)
    {
        // put new arrivals into the ready list
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].arrivalTime == curTime)
            {
                readyList.push_back(i); // add it here
            }
        }

        // age all processes that are already waiting (before adding old runner)
        for (int idx : readyList)
        {
            processes[idx].currentPriority++; // bump priority a bit
        }

        // if something was running put it back with original priority
        if (runningProc != -1)
        {
            processes[runningProc].currentPriority = processes[runningProc].priority; // reset to base
            readyList.push_back(runningProc); // add to end of list
            runningProc = -1; // cpu free now
        }

        // pick the one with highest current priority
        // if tie it takes the first one found (earliest in vector)
        if (!readyList.empty())
        {
            int bestPos = 0;
            for (size_t k = 1; k < readyList.size(); k++)
            {
                if (processes[readyList[k]].currentPriority > processes[readyList[bestPos]].currentPriority)
                {
                    bestPos = k; // better priority
                }
            }
            runningProc = readyList[bestPos]; // this runs now
            readyList.erase(readyList.begin() + bestPos); // remove from waiting
        }

        // mark the trace for this time unit
        if (runningProc != -1)
        {
            *(processesPrintingArray + runningProc * maxSeconds + curTime) = '*'; // show running
        }
        for (int idx : readyList)
        {
            *(processesPrintingArray + idx * maxSeconds + curTime) = '.'; // show waiting
        }
    }
}

void Scheduler::printTracing()
{
    for (int process = 0; process < numberOfProcesses; process++)
    {
        cout << processes[process].processName << "     |";
        for (int time = 0; time < maxSeconds; time++)
            cout << *(processesPrintingArray + process * maxSeconds + time) << '|';
        cout << " \n";
    }
}
void Scheduler::printStats()
{
    float sum, mean, sum2;
    cout << "Process    |";
    for (int i = 0; i < numberOfProcesses; i++)
        cout << "  " << processes[i].processName << "  |";
    cout << endl;
    cout << "Arrival    |";
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].arrivalTime < 10)
            cout << "  " << processes[i].arrivalTime << "  |";
        else
            cout << " " << processes[i].arrivalTime << "  |";
    }
    cout << endl;
    cout << "Service    |";
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].arrivalTime < 10)
            cout << "  " << processes[i].serveTime << "  |";
        else
            cout << " " << processes[i].serveTime << "  |";
    }
    cout << " Mean|" << endl;
    cout << "Finish     |";
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].finishTime >= 10)
            cout << " " << processes[i].finishTime << "  |";
        else
            cout << "  " << processes[i].finishTime << "  |";
    }
    cout << "-----|" << endl;
    cout << "Turnaround |";
    for (int i = 0; i < numberOfProcesses; i++)
    {

        if (processes[i].turnAroundTime >= 10)
            cout << " " << (int)processes[i].turnAroundTime << "  |";
        else
            cout << "  " << (int)processes[i].turnAroundTime << "  |";
        sum += processes[i].turnAroundTime;
    }
    cout << fixed;
    cout << setprecision(2);
    mean = (sum * 1.0) / numberOfProcesses;
    if (mean >= 10)
        cout << mean << "|";
    else
        cout << " " << mean << "|";
    cout << endl;
    cout << "NormTurn   |";
    sum2 = 0;
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].NormTurnTime > 10)
            cout << processes[i].NormTurnTime << "|";
        else
            cout << " " << processes[i].NormTurnTime << "|";
        sum2 += (processes[i].NormTurnTime * 1.0);
    }

    mean = (sum2 * 1.0) / numberOfProcesses;
    if (mean > 10)
        cout << mean << "|";
    else
        cout << " " << mean << "|";
    cout << endl;
}
void Scheduler::clearTables()
{

    for (int i = 0; i < numberOfProcesses; i++)
    {
        for (int j = 0; j < maxSeconds; j++)
            *(processesPrintingArray + i * maxSeconds + j) = ' ';
    }
    for (int i = 0; i < numberOfProcesses; i++)
    {
        processes[i].finishTime = 0;
        processes[i].turnAroundTime = 0;
        processes[i].NormTurnTime = 0;
        processes[i].processState = ' ';
        processes[i].remainingTime = processes[i].serveTime;
    }
    processorBusy = false;
    while (!readyQueue.empty())
        readyQueue.pop();
    while (!readyPriorityQueue.empty())
        readyPriorityQueue.pop();
}
void Scheduler::splitPolicyAndParameter(string str)
{
    string w = "";
    pair<int, int> policies;
    bool parameterExists = false;
    policies.second = -1;
    for (int i = 0; i < str.length(); i++)
    {
        if (str[i] == '-')
        {
            parameterExists = true;
            policies.first = stoi(w);
            w = "";
        }
        else if (str[i] == ',')
        {
            if (parameterExists)
                policies.second = stoi(w);
            else
            {
                policies.first = stoi(w);
                policies.second = -1;
            }
            w = "";
            schedulongPoliceis.push_back(policies);
            parameterExists = false;
        }
        else
            w = w + str[i];
    }
    if (parameterExists)
        policies.second = stoi(w);
    else
        policies.first = stoi(w);
    schedulongPoliceis.push_back(policies);
}
void Scheduler::splitPrcoessAndTimes(string str, int id)
{
    Process process;
    string w = "";
    process.processName = str[0];
    for (int i = 2; i < str.length(); i++)
    {
        if (str[i] == ',')
        {
            process.arrivalTime = stoi(w);
            w = "";
        }
        else
            w = w + str[i];
    }
    processorBusy = false;
    process.processState = ' ';
    if (schedulongPoliceis[0].first == 8)
    {
        process.priority = stoi(w);
        process.currentPriority = stoi(w);
    }
    else
        process.serveTime = stoi(w);
    process.remainingTime = process.serveTime;
    process.waitingTime = 0;
    process.id = id;
    processes.push_back(process);
}
void Scheduler::readFile()
{
    processorBusy = false;
    string temp1, temp2;
    cin >> type;
    cin >> temp1;
    splitPolicyAndParameter(temp1);
    cin >> maxSeconds;
    cin >> numberOfProcesses;

    for (int i = 0; i < numberOfProcesses; i++)
    {
        cin >> temp2;
        splitPrcoessAndTimes(temp2, i);
    }
    processesPrintingArray = new char[numberOfProcesses * maxSeconds];
    currentProcess.processName = 0;
    currentProcess.q = 0;
    clearTables();
}
void Scheduler::printHeader()
{
    for (int i = 0; i < maxSeconds + 1; i++)
        cout << i % 10 << ' ';
    cout << "\n";
    printDashes();
}
void Scheduler::printDashes()
{
    cout << "------------------------------------------------";
}
int main(void)
{
    Scheduler scheduler;
    scheduler.readFile();
    scheduler.execute();
    return 0;
}