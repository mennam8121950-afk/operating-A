#include "Scheduler.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <queue>

ScheduleReport Scheduler::buildReport(
    const std::string& algoName,
    const std::vector<Process>& originalProcs,
    const std::vector<int>& completionTimes,
    const std::vector<GanttBlock>& gantt
) {
    ScheduleReport report;
    report.algorithmName = algoName;
    report.gantt = gantt;

    double sumWT = 0.0;
    double sumTAT = 0.0;

    for (size_t i = 0; i < originalProcs.size(); ++i) {
        ProcessResult r;
        r.id = originalProcs[i].id;
        r.arrivalTime = originalProcs[i].arrivalTime;
        r.burstTime = originalProcs[i].burstTime;
        r.priority = originalProcs[i].priority;
        r.completionTime = completionTimes[i];
        r.turnaroundTime = r.completionTime - r.arrivalTime;
        r.waitingTime = r.turnaroundTime - r.burstTime;

        sumWT += r.waitingTime;
        sumTAT += r.turnaroundTime;
        report.results.push_back(r);
    }

    if (!originalProcs.empty()) {
        report.avgWaitingTime = sumWT / originalProcs.size();
        report.avgTurnaroundTime = sumTAT / originalProcs.size();
    }

    return report;
}

ScheduleReport Scheduler::runFCFS(std::vector<Process> procs) {
    int n = static_cast<int>(procs.size());
    std::vector<int> indices(n);
    for (int i = 0; i < n; ++i) indices[i] = i;

    std::sort(indices.begin(), indices.end(), [&](int a, int b) {
        if (procs[a].arrivalTime != procs[b].arrivalTime)
            return procs[a].arrivalTime < procs[b].arrivalTime;
        return a < b;
    });

    int currentTime = 0;
    std::vector<int> ct(n, 0);
    std::vector<GanttBlock> gantt;

    for (int idx : indices) {
        if (currentTime < procs[idx].arrivalTime) {
            gantt.push_back({"IDLE", currentTime, procs[idx].arrivalTime});
            currentTime = procs[idx].arrivalTime;
        }
        int start = currentTime;
        currentTime += procs[idx].burstTime;
        ct[idx] = currentTime;
        gantt.push_back({procs[idx].id, start, currentTime});
    }

    return buildReport("FCFS", procs, ct, gantt);
}

ScheduleReport Scheduler::runSJF(std::vector<Process> procs) {
    int n = static_cast<int>(procs.size());
    std::vector<bool> done(n, false);
    std::vector<int> ct(n, 0);
    std::vector<GanttBlock> gantt;

    int completed = 0;
    int currentTime = 0;

    while (completed < n) {
        int bestIdx = -1;
        for (int i = 0; i < n; ++i) {
            if (!done[i] && procs[i].arrivalTime <= currentTime) {
                if (bestIdx == -1 ||
                    procs[i].burstTime < procs[bestIdx].burstTime ||
                    (procs[i].burstTime == procs[bestIdx].burstTime &&
                     procs[i].arrivalTime < procs[bestIdx].arrivalTime)) {
                    bestIdx = i;
                }
            }
        }

        if (bestIdx == -1) {
            int nextArrival = -1;
            for (int i = 0; i < n; ++i) {
                if (!done[i] && (nextArrival == -1 || procs[i].arrivalTime < nextArrival)) {
                    nextArrival = procs[i].arrivalTime;
                }
            }
            gantt.push_back({"IDLE", currentTime, nextArrival});
            currentTime = nextArrival;
        } else {
            int start = currentTime;
            currentTime += procs[bestIdx].burstTime;
            ct[bestIdx] = currentTime;
            done[bestIdx] = true;
            ++completed;
            gantt.push_back({procs[bestIdx].id, start, currentTime});
        }
    }

    return buildReport("SJF (Non-Preemptive)", procs, ct, gantt);
}

ScheduleReport Scheduler::runSRTF(std::vector<Process> procs) {
    int n = static_cast<int>(procs.size());
    std::vector<int> rem(n);
    for (int i = 0; i < n; ++i) rem[i] = procs[i].burstTime;

    std::vector<int> ct(n, 0);
    std::vector<GanttBlock> gantt;

    int completed = 0;
    int currentTime = 0;
    std::string currentLabel = "";
    int blockStart = 0;

    auto pushBlock = [&](const std::string& label, int start, int end) {
        if (label.empty() || start >= end) return;
        if (!gantt.empty() && gantt.back().pid == label && gantt.back().endTime == start) {
            gantt.back().endTime = end;
        } else {
            gantt.push_back({label, start, end});
        }
    };

    while (completed < n) {
        int bestIdx = -1;
        for (int i = 0; i < n; ++i) {
            if (rem[i] > 0 && procs[i].arrivalTime <= currentTime) {
                if (bestIdx == -1 ||
                    rem[i] < rem[bestIdx] ||
                    (rem[i] == rem[bestIdx] && procs[i].arrivalTime < procs[bestIdx].arrivalTime)) {
                    bestIdx = i;
                }
            }
        }

        std::string nextLabel = (bestIdx == -1) ? "IDLE" : procs[bestIdx].id;
        if (nextLabel != currentLabel) {
            if (!currentLabel.empty()) {
                pushBlock(currentLabel, blockStart, currentTime);
            }
            currentLabel = nextLabel;
            blockStart = currentTime;
        }

        if (bestIdx == -1) {
            ++currentTime;
        } else {
            --rem[bestIdx];
            ++currentTime;
            if (rem[bestIdx] == 0) {
                ct[bestIdx] = currentTime;
                ++completed;
            }
        }
    }

    if (!currentLabel.empty()) {
        pushBlock(currentLabel, blockStart, currentTime);
    }

    return buildReport("SRTF (Preemptive SJF)", procs, ct, gantt);
}

ScheduleReport Scheduler::runPriority(std::vector<Process> procs) {
    int n = static_cast<int>(procs.size());
    std::vector<bool> done(n, false);
    std::vector<int> ct(n, 0);
    std::vector<GanttBlock> gantt;

    int completed = 0;
    int currentTime = 0;

    while (completed < n) {
        int bestIdx = -1;
        for (int i = 0; i < n; ++i) {
            if (!done[i] && procs[i].arrivalTime <= currentTime) {
                if (bestIdx == -1 ||
                    procs[i].priority < procs[bestIdx].priority ||
                    (procs[i].priority == procs[bestIdx].priority &&
                     procs[i].arrivalTime < procs[bestIdx].arrivalTime)) {
                    bestIdx = i;
                }
            }
        }

        if (bestIdx == -1) {
            int nextArrival = -1;
            for (int i = 0; i < n; ++i) {
                if (!done[i] && (nextArrival == -1 || procs[i].arrivalTime < nextArrival)) {
                    nextArrival = procs[i].arrivalTime;
                }
            }
            gantt.push_back({"IDLE", currentTime, nextArrival});
            currentTime = nextArrival;
        } else {
            int start = currentTime;
            currentTime += procs[bestIdx].burstTime;
            ct[bestIdx] = currentTime;
            done[bestIdx] = true;
            ++completed;
            gantt.push_back({procs[bestIdx].id, start, currentTime});
        }
    }

    return buildReport("Priority (Non-Preemptive)", procs, ct, gantt);
}

ScheduleReport Scheduler::runRR(std::vector<Process> procs, int quantum) {
    int n = static_cast<int>(procs.size());
    if (quantum <= 0) quantum = 1;

    std::vector<int> indices(n);
    for (int i = 0; i < n; ++i) indices[i] = i;
    std::sort(indices.begin(), indices.end(), [&](int a, int b) {
        if (procs[a].arrivalTime != procs[b].arrivalTime)
            return procs[a].arrivalTime < procs[b].arrivalTime;
        return a < b;
    });

    std::vector<int> rem(n);
    for (int i = 0; i < n; ++i) rem[i] = procs[i].burstTime;

    std::vector<bool> inQueue(n, false);
    std::queue<int> q;
    std::vector<int> ct(n, 0);
    std::vector<GanttBlock> gantt;

    int currentTime = 0;
    int completed = 0;
    size_t nextArrivalPtr = 0;

    auto pushArrivals = [&](int t) {
        while (nextArrivalPtr < indices.size() && procs[indices[nextArrivalPtr]].arrivalTime <= t) {
            int idx = indices[nextArrivalPtr++];
            if (!inQueue[idx] && rem[idx] > 0) {
                inQueue[idx] = true;
                q.push(idx);
            }
        }
    };

    if (n > 0 && procs[indices[0]].arrivalTime > 0) {
        gantt.push_back({"IDLE", 0, procs[indices[0]].arrivalTime});
        currentTime = procs[indices[0]].arrivalTime;
    }
    pushArrivals(currentTime);

    while (completed < n) {
        if (q.empty()) {
            if (nextArrivalPtr < indices.size()) {
                int nextT = procs[indices[nextArrivalPtr]].arrivalTime;
                if (currentTime < nextT) {
                    gantt.push_back({"IDLE", currentTime, nextT});
                    currentTime = nextT;
                }
                pushArrivals(currentTime);
            } else {
                break;
            }
        }

        int idx = q.front();
        q.pop();
        inQueue[idx] = false;

        int execTime = std::min(quantum, rem[idx]);
        int start = currentTime;
        currentTime += execTime;
        rem[idx] -= execTime;
        gantt.push_back({procs[idx].id, start, currentTime});

        pushArrivals(currentTime);

        if (rem[idx] > 0) {
            inQueue[idx] = true;
            q.push(idx);
        } else {
            ct[idx] = currentTime;
            ++completed;
        }
    }

    return buildReport("Round Robin (Q=" + std::to_string(quantum) + ")", procs, ct, gantt);
}

void Scheduler::printReport(const ScheduleReport& report) {
    std::cout << "\n=== " << report.algorithmName << " ===\n";

    std::cout << "Gantt Chart:\n";
    for (const auto& b : report.gantt) {
        std::cout << "| " << b.pid << " (" << b.startTime << "-" << b.endTime << ") ";
    }
    std::cout << "|\n\n";

    std::cout << std::left
              << std::setw(8) << "PID"
              << std::setw(8) << "AT"
              << std::setw(8) << "BT"
              << std::setw(8) << "Prio"
              << std::setw(8) << "CT"
              << std::setw(8) << "TAT"
              << std::setw(8) << "WT" << "\n";

    for (const auto& r : report.results) {
        std::cout << std::left
                  << std::setw(8) << r.id
                  << std::setw(8) << r.arrivalTime
                  << std::setw(8) << r.burstTime
                  << std::setw(8) << r.priority
                  << std::setw(8) << r.completionTime
                  << std::setw(8) << r.turnaroundTime
                  << std::setw(8) << r.waitingTime << "\n";
    }

    std::cout << std::fixed << std::setprecision(2)
              << "\nAverage Waiting Time (WT): " << report.avgWaitingTime
              << "\nAverage Turnaround Time (TAT): " << report.avgTurnaroundTime << "\n\n";
}