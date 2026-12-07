#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <limits>

using namespace std;


struct Process
{
    string name;
    int arrivalTime;
    int burstTime;

    int startTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
    int responseTime;
};


int readInteger(string message)
{
    string input;
    int value;
    char extra;

    while (true)
    {
        cout << message;
        getline(cin, input);

        stringstream ss(input);

        if (ss >> value && !(ss >> extra))
        {
            return value;
        }

        cout << "Invalid input! Enter a whole number.\n";
    }
}


void fcfs(vector<Process>& processes)
{
   
    stable_sort(processes.begin(), processes.end(),
        [](const Process& a, const Process& b)
        {
            return a.arrivalTime < b.arrivalTime;
        });

    int currentTime = 0;

    for (int i = 0; i < processes.size(); i++)
    {
        
        processes[i].startTime =
            max(currentTime, processes[i].arrivalTime);

        
        processes[i].completionTime =
            processes[i].startTime + processes[i].burstTime;

        
        processes[i].turnaroundTime =
            processes[i].completionTime - processes[i].arrivalTime;

        
        processes[i].waitingTime =
            processes[i].turnaroundTime - processes[i].burstTime;

        
        processes[i].responseTime =
            processes[i].startTime - processes[i].arrivalTime;

        
        currentTime = processes[i].completionTime;
    }
}


void printTable(const vector<Process>& processes)
{
    double totalWT = 0;
    double totalTAT = 0;
    double totalRT = 0;

    cout << "\n========== FCFS RESULTS ==========\n";

    cout << left
         << setw(10) << "Process"
         << setw(8) << "AT"
         << setw(8) << "BT"
         << setw(8) << "ST"
         << setw(8) << "CT"
         << setw(8) << "TAT"
         << setw(8) << "WT"
         << setw(8) << "RT" << endl;

    for (int i = 0; i < processes.size(); i++)
    {
        cout << left
             << setw(10) << processes[i].name
             << setw(8) << processes[i].arrivalTime
             << setw(8) << processes[i].burstTime
             << setw(8) << processes[i].startTime
             << setw(8) << processes[i].completionTime
             << setw(8) << processes[i].turnaroundTime
             << setw(8) << processes[i].waitingTime
             << setw(8) << processes[i].responseTime
             << endl;

        totalWT += processes[i].waitingTime;
        totalTAT += processes[i].turnaroundTime;
        totalRT += processes[i].responseTime;
    }

    int n = processes.size();

    cout << fixed << setprecision(2);

    cout << "\nAverage Waiting Time = "
         << totalWT / n << endl;

    cout << "Average Turnaround Time = "
         << totalTAT / n << endl;

    cout << "Average Response Time = "
         << totalRT / n << endl;
}


void printGantt(const vector<Process>& processes)
{
    int currentTime = 0;

    cout << "\n========== GANTT CHART ==========\n";

    cout << currentTime;

    for (int i = 0; i < processes.size(); i++)
    {
        
        if (processes[i].startTime > currentTime)
        {
            cout << " | Idle | "
                 << processes[i].startTime;
        }

        cout << " | " << processes[i].name
             << " | " << processes[i].completionTime;

        currentTime = processes[i].completionTime;
    }

    cout << endl;
}

int main()
{
    cout << "===== FCFS CPU Scheduling =====\n";

    int n;

    while (true)
    {
        n = readInteger("Enter number of processes: ");

        if (n > 0)
            break;

        cout << "Number of processes must be greater than zero.\n";
    }

    vector<Process> processes(n);

    for (int i = 0; i < n; i++)
    {
        cout << "\nProcess " << i + 1 << endl;

        cout << "Enter process name: ";
        getline(cin, processes[i].name);

        while (processes[i].name.empty())
        {
            cout << "Name cannot be empty. Enter process name: ";
            getline(cin, processes[i].name);
        }

        while (true)
        {
            processes[i].arrivalTime =
                readInteger("Enter Arrival Time (AT): ");

            if (processes[i].arrivalTime >= 0)
                break;

            cout << "Arrival Time must be zero or greater.\n";
        }

        while (true)
        {
            processes[i].burstTime =
                readInteger("Enter Burst Time (BT): ");

            if (processes[i].burstTime > 0)
                break;

            cout << "Burst Time must be greater than zero.\n";
        }
    }

    fcfs(processes);

    printTable(processes);

    printGantt(processes);

    return 0;
}
