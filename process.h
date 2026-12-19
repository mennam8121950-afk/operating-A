#ifndef PROCESS_H
#define PROCESS_H

#include <string>
#include <vector>

struct Process {
    std::string id;
    int arrivalTime;
    int burstTime;
    int priority;

    int remainingTime = 0;
    int completionTime = 0;
    int turnaroundTime = 0;
    int waitingTime = 0;
};

class ProcessManager {
private:
    std::vector<Process> processes;
    int nextProcessNumber = 1;

public:
    void addProcess(int arrivalTime, int burstTime, int priority = 1);
    bool deleteProcess(const std::string& id);
    bool modifyProcess(const std::string& id, int newArrival, int newBurst, bool updatePriority = false, int newPriority = 1);
    void displayProcesses() const;
    const std::vector<Process>& getProcesses() const;
    void resetMetrics();
};

#endif