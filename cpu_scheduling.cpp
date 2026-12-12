#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <queue>
#include <cmath>
#include <limits>
#include <algorithm>
using namespace std;
vector<pair<int, int>> algorithms;
string mode;
int lastInstant, n;

struct Process
{
    char name;
    int arrival_time;
    int s; // service_time for algorithms from 1 to 7 , priority for algorithm 8
};
vector<Process> processes;
struct Result
{
    string policy;
    vector<int> running;
    vector<int> finish_time;
};

Result FCFS()
{
    Result r;
    r.running.assign(lastInstant, -1);
    r.finish_time.assign(n, -1);
    // Sort process indices by arrival time
    vector<int> order;
    for (int i = 0; i < n; i++)
        order.push_back(i);

    stable_sort(order.begin(), order.end(), [](int a, int b)
                { return processes[a].arrival_time < processes[b].arrival_time; });

    int t = 0;
    int index = 0;

    while (index < n)
    {
        int current = order[index];

        // waiting until the process arrives
        if (t < processes[current].arrival_time)
            t = processes[current].arrival_time;

        // execute the process
        int startTime = t;
        int endTime = startTime + processes[current].s;

        for (int j = startTime; j < endTime && j < lastInstant; j++)
            r.running[j] = current;

        r.finish_time[current] = endTime;

        t = endTime;
        index++;
    }

    r.policy = "FCFS";
    return r;
}

Result RR(int timeQuantum)
{
    Result r;
    r.running.assign(lastInstant, -1);
    r.finish_time.assign(n, -1);

    // Sort process indices by arrival time
    vector<int> order;
    for (int i = 0; i < n; i++)
        order.push_back(i);

    stable_sort(order.begin(), order.end(), [](int a, int b)
                { return processes[a].arrival_time < processes[b].arrival_time; });

    int currentTime = 0;
    int index = 0; // index to track the next process to arrive
    vector<int> remainingTime(n);
    for (int i = 0; i < n; i++)
        remainingTime[i] = processes[i].s;

    queue<int> readyQueue;

    while (index < n || !readyQueue.empty())
    {

        // Add any new processes that have arrived to the ready queue
        while (index < n && processes[order[index]].arrival_time <= currentTime)
        {
            readyQueue.push(order[index]);
            index++;
        }
        // If the ready queue is empty, move the current time to the next process arrival time
        if (readyQueue.empty())
        {
            currentTime = processes[order[index]].arrival_time;
            continue;
        }

        // Get the next process from the ready queue
        int currentProcessIndex = readyQueue.front();
        readyQueue.pop();

        int startTime = currentTime;
        int execTime = min(timeQuantum, remainingTime[currentProcessIndex]);
        currentTime += execTime;
        int endTime = currentTime;
        remainingTime[currentProcessIndex] -= execTime;

        // Save the execution order result
        for (int j = startTime; j < endTime && j < lastInstant; j++)
            r.running[j] = currentProcessIndex;

        if (remainingTime[currentProcessIndex] == 0)
            r.finish_time[currentProcessIndex] = endTime;

        // Add any new processes that have arrived during the execution time to the ready queue
        while (index < n && processes[order[index]].arrival_time <= currentTime)
        {
            readyQueue.push(order[index]);
            index++;
        }

        // If the process is not finished, put it back in the ready queue
        if (remainingTime[currentProcessIndex] > 0)
            readyQueue.push(currentProcessIndex);
    }

    r.policy = "RR-" + to_string(timeQuantum);
    return r;
}

Result SPN()
{
    Result r;
    r.running.assign(lastInstant, -1);
    r.finish_time.assign(n, -1);

    // Sort process indices by arrival time
    vector<int> order;
    for (int i = 0; i < n; i++)
        order.push_back(i);

    stable_sort(order.begin(), order.end(), [](int a, int b)
                { return processes[a].arrival_time < processes[b].arrival_time; });

    int currentTime = 0;
    int index = 0; // index to track the next process to arrive

    while (index < n)
    {
        // Find the next process with the shortest service time that has arrived
        int shortestIndex = -1;
        for (int i = index; i < n; i++)
        {
            if (processes[order[i]].arrival_time <= currentTime)
            {
                if (shortestIndex == -1 || processes[order[i]].s < processes[order[shortestIndex]].s)
                {
                    shortestIndex = i;
                }
            }
        }

        // If no process has arrived yet, move time forward to the next arrival (idle time)
        if (shortestIndex == -1)
        {
            currentTime = processes[order[index]].arrival_time;
            continue;
        }

        // Execute the selected process
        int currentProcessIndex = order[shortestIndex];
        int startTime = currentTime;
        int endTime = startTime + processes[currentProcessIndex].s;

        for (int j = startTime; j < endTime && j < lastInstant; j++)
            r.running[j] = currentProcessIndex;

        r.finish_time[currentProcessIndex] = endTime;

        currentTime = endTime;

        // Move the executed process to the front of the order list
        swap(order[shortestIndex], order[index]);
        index++;
    }

    r.policy = "SPN";
    return r;
}

Result SRT()
{
    Result r;
    r.running.assign(lastInstant, -1);
    r.finish_time.assign(n, -1);

    int currentTime = 0;
    vector<int> remainingTime(n);

    for (int i = 0; i < n; i++)
        remainingTime[i] = processes[i].s;

    int completed = 0;

    while (completed < n)
    {
        int shortestIndex = -1;

        // Find the process with the shortest remaining time
        for (int i = 0; i < n; i++)
        {
            if (processes[i].arrival_time <= currentTime && remainingTime[i] > 0)
            {
                if (shortestIndex == -1 || remainingTime[i] < remainingTime[shortestIndex])
                {
                    shortestIndex = i;
                }
            }
        }

        // If no process is ready, move time forward
        if (shortestIndex == -1)
        {
            currentTime++;
            continue;
        }

        // Execute the selected process for 1 time unit
        if (currentTime < lastInstant)
            r.running[currentTime] = shortestIndex;

        remainingTime[shortestIndex]--;
        currentTime++;

        // If the process is finished, record its finish time
        if (remainingTime[shortestIndex] == 0)
        {
            r.finish_time[shortestIndex] = currentTime;
            completed++;
        }
    }
    r.policy = "SRT";
    return r;
}

Result HRRN()
{
    Result r;
    r.running.assign(lastInstant, -1);
    r.finish_time.assign(n, -1);

    int currentTime = 0;
    int completed = 0;

    while (completed < n)
    {
        int highestIndex = -1;
        double highestResponseRatio = -1.0;

        // Find the process with the highest response ratio
        for (int i = 0; i < n; i++)
        {
            if (processes[i].arrival_time <= currentTime && r.finish_time[i] == -1)
            {
                double waitingTime = currentTime - processes[i].arrival_time;
                double responseRatio = (double)(waitingTime + processes[i].s) / processes[i].s;

                if (responseRatio > highestResponseRatio)
                {
                    highestResponseRatio = responseRatio;
                    highestIndex = i;
                }
            }
        }

        // If no process is ready, move time forward
        if (highestIndex == -1)
        {
            currentTime++;
            continue;
        }

        // Execute the selected process to completion
        int startTime = currentTime;
        int endTime = startTime + processes[highestIndex].s;

        for (int j = startTime; j < endTime && j < lastInstant; j++)
            r.running[j] = highestIndex;

        r.finish_time[highestIndex] = endTime;
        completed++;
        currentTime = endTime;
    }
    r.policy = "HRRN";
    return r;
}

Result FB_1()
{
    Result r;
    r.running.assign(lastInstant, -1);
    r.finish_time.assign(n, -1);
    vector<queue<int>> queue(lastInstant + 2);
    vector<int> service(n);
    for (int i = 0; i < n; i++)
        service[i] = processes[i].s;
    for (int t = 0; t < lastInstant; t++)
    {
        for (int i = 0; i < n; i++)
        {
            if (processes.at(i).arrival_time == t)
            {
                queue.at(0).push(i);
            }
        }
        int current = -1;
        int q_num = 0;
        for (; q_num < (int)queue.size(); q_num++)
        {
            if (!queue.at(q_num).empty())
            {
                current = queue.at(q_num).front();
                queue.at(q_num).pop();
                break;
            }
        }
        if (current == -1)
            continue;
        r.running[t] = current;
        service[current]--;
        if (service[current] == 0)
        {
            r.finish_time[current] = t + 1;
        }
        else
        {
            bool othersWaiting = false;
            for (int i = 0; i < (int)queue.size(); i++)
                if (!queue[i].empty())
                {
                    othersWaiting = true;
                    break;
                }
            for (int i = 0; i < n; i++)
                if (processes[i].arrival_time == t + 1)
                {
                    othersWaiting = true;
                    break;
                }

            queue[othersWaiting ? q_num + 1 : q_num].push(current);
        }
    }
    r.policy = "FB-1";
    return r;
}

Result FB_2i()
{
    Result r;
    r.running.assign(lastInstant, -1);
    r.finish_time.assign(n, -1);
    vector<queue<int>> queues(lastInstant + 2);
    vector<int> service(n);
    for (int i = 0; i < n; i++)
        service[i] = processes[i].s;
    for (int i = 0; i < n; i++)
    {
        if (processes[i].arrival_time == 0)
        {
            queues[0].push(i);
        }
    }
    for (int t = 0; t < lastInstant;)
    {
        int current = -1;
        int q_num = 0;
        for (; q_num < (int)queues.size(); q_num++)
        {
            if (!queues[q_num].empty())
            {
                current = queues[q_num].front();
                queues[q_num].pop();
                break;
            }
        }
        if (current == -1)
        {
            t++;
            for (int i = 0; i < n; i++)
            {
                if (processes[i].arrival_time == t)
                {
                    queues[0].push(i);
                }
            }
            continue;
        }
        int quantum = (int)pow(2, q_num);
        while (quantum > 0 && service[current] > 0 && t < lastInstant)
        {
            r.running[t] = current;
            t++;
            quantum--;
            service[current]--;
            for (int i = 0; i < n; i++)
            {
                if (processes[i].arrival_time == t)
                {
                    queues[0].push(i);
                    service[i] = processes[i].s;
                }
            }
        }
        if (service[current] == 0)
        {
            r.finish_time[current] = t;
        }
        else
        {
            bool othersWaiting = false;
            for (int i = 0; i < (int)queues.size(); i++)
                if (!queues[i].empty())
                {
                    othersWaiting = true;
                    break;
                }

            queues[othersWaiting ? q_num + 1 : q_num].push(current);
        }
    }
    r.policy = "FB-2i";
    return r;
}

Result aging(int q)
{
    Result r;
    r.running.assign(lastInstant, -1);
    r.finish_time.assign(n, -1);
    vector<int> ready(n);
    vector<int> priority(n);
    for (int i = 0; i < n; i++)
    {
        priority[i] = processes[i].s;
        ready[i] = processes[i].arrival_time;
    }
    int t = 0;
    int current = -1;
    while (t < lastInstant)
    {
        if (current != -1)
        {
            priority[current] = processes[current].s;
            ;
        }
        for (int i = 0; i < n; i++)
        {
            if (processes[i].arrival_time <= t && i != current)
            {
                priority[i] += 1;
            }
        }
        int highest_prio = -1;
        for (int i = 0; i < n; i++)
        {
            if (processes[i].arrival_time > t)
                continue;
            if (highest_prio == -1 || priority[i] > priority[highest_prio] || (priority[i] == priority[highest_prio] && ready[i] < ready[highest_prio]))
            {
                highest_prio = i;
            }
        }
        if (highest_prio == -1)
        {
            current = -1;
            t++;
            continue;
        }
        else
        {
            current = highest_prio;
            for (int j = 0; j < q && t < lastInstant; j++)
            {
                r.running[t] = current;
                t++;
            }
            ready[current] = t;
        }
    }
    r.policy = "Aging";
    return r;
}
void read_file()
{
    string algorithmstr;
    getline(cin, mode);
    getline(cin, algorithmstr);
    cin >> lastInstant;
    cin >> n;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    for (int i = n; i > 0; i--)
    {
        string line;
        getline(cin, line);
        stringstream s(line);
        string name, arrival, s_value;
        getline(s, name, ',');
        getline(s, arrival, ',');
        getline(s, s_value, ',');

        Process P;
        P.name = name[0];
        P.arrival_time = stoi(arrival);
        P.s = stoi(s_value);

        processes.push_back(P);
    }
    stringstream s(algorithmstr);
    string a;
    while (getline(s, a, ','))
    {
        size_t dash = a.find('-');
        if (dash != string::npos)
        {
            int algo = stoi(a.substr(0, dash));
            int q = stoi(a.substr(dash + 1));
            algorithms.push_back({algo, q});
        }
        else
        {
            int algorithm = stoi(a);
            algorithms.push_back({algorithm, -1});
        }
    }
}

void trace(Result r)
{
    printf("%-6s", r.policy.c_str());
    int t = 0;
    for (int i = 0; i <= lastInstant; i++)
    {
        printf("%d ", t % 10);
        t++;
        if (t == 10)
            t = 0;
    }
    cout << '\n';
    cout << "------------------------------------------------" << '\n';
    for (int i = 0; i < n; i++)
    {
        printf("%-6c|", processes[i].name);
        for (int j = 0; j < lastInstant; j++)
        {
            if (r.running[j] == i)
            {
                printf("*|");
            }
            else if (j >= processes[i].arrival_time && (r.finish_time[i] == -1 || j < r.finish_time[i]))
            {
                printf(".|");
            }
            else
            {
                printf(" |");
            }
        }
        printf(" \n");
    }
    cout << "------------------------------------------------" << '\n'
         << '\n';
}

void stats(Result r)
{
    cout << r.policy << '\n';
    printf("%-11s|", "Process");
    for (int i = 0; i < n; i++)
    {
        printf("  %c  |", processes[i].name);
    }
    printf("\n");
    printf("%-11s|", "Arrival");
    for (int i = 0; i < n; i++)
    {
        printf("%3d  |", processes[i].arrival_time);
    }
    printf("\n");
    printf("%-11s|", "Service");
    for (int i = 0; i < n; i++)
    {
        printf("%3d  |", processes[i].s);
    }
    printf(" Mean|\n");
    printf("%-11s|", "Finish");
    for (int i = 0; i < n; i++)
    {
        printf("%3d  |", r.finish_time[i]);
    }
    printf("-----|\n");
    printf("%-11s|", "Turnaround");
    vector<int> turnaround;
    int sum_turn = 0;
    for (int i = 0; i < n; i++)
    {
        int x = r.finish_time[i] - processes[i].arrival_time;
        turnaround.push_back(x);
        printf("%3d  |", x);
        sum_turn += x;
    }
    printf("%5.2f|\n", (double)sum_turn / n);
    printf("%-11s|", "NormTurn");
    float sum_norm = 0.0;
    for (int i = 0; i < n; i++)
    {
        double x = (double)turnaround[i] / processes[i].s;
        printf("%5.2f|", x);
        sum_norm += x;
    }
    printf("%5.2f|\n\n", (double)sum_norm / n);
}

void execute()
{
    for (auto a : algorithms)
    {
        Result r;
        switch (a.first)
        {
        case 1:
            r = FCFS();
            break;
        case 2:
            r = RR(a.second);
            break;
        case 3:
            r = SPN();
            break;
        case 4:
            r = SRT();
            break;
        case 5:
            r = HRRN();
            break;
        case 6:
            r = FB_1();
            break;
        case 7:
            r = FB_2i();
            break;
        case 8:
            r = aging(a.second);
            break;
        }
        if (mode == "trace")
        {
            trace(r);
        }
        if (mode == "stats")
        {
            stats(r);
        }
    }
}

int main()
{
    read_file();
    execute();
    return 0;
}