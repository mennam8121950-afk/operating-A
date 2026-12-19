#pragma once
#include "Process.h"
#include <string>
#include <vector>

struct GanttBlock {
    std::string pid;
    int startTime;
    int endTime;
};

struct ProcessResult {
    std::string id;
    int arrivalTime;
    int burstTime;
    int priority;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
};

struct ScheduleReport {
    std::string algorithmName;
    std::vector<GanttBlock> gantt;
    std::vector<ProcessResult> results;
    double avgWaitingTime = 0.0;
    double avgTurnaroundTime = 0.0;
};

class Scheduler {
public:
    ScheduleReport runFCFS(std::vector<Process> procs);
    ScheduleReport runSJF(std::vector<Process> procs);
    ScheduleReport runSRTF(std::vector<Process> procs);
    ScheduleReport runPriority(std::vector<Process> procs);
    ScheduleReport runRR(std::vector<Process> procs, int quantum);

    static void printReport(const ScheduleReport& report);

private:
    static ScheduleReport buildReport(
        const std::string& algoName,
        const std::vector<Process>& originalProcs,
        const std::vector<int>& completionTimes,
        const std::vector<GanttBlock>& gantt
    );
};