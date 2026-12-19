#include "process.h"
;
#include <iostream>
#include <iomanip>
#include <algorithm>

void ProcessManager::addProcess(int arrivalTime, int burstTime, int priority) {
    Process p;
    p.id = "P" + std::to_string(nextProcessNumber++);
    p.arrivalTime = arrivalTime;
    p.burstTime = burstTime;
    p.priority = priority;
    p.remainingTime = burstTime;

    processes.push_back(p);
    std::cout << "[OK] Process " << p.id
              << " added (AT = " << p.arrivalTime
              << ", BT = " << p.burstTime
              << ", Priority = " << p.priority << ")\n";
}

bool ProcessManager::deleteProcess(const std::string& id) {
    auto it = std::find_if(processes.begin(), processes.end(),
                           [&](const Process& p) { return p.id == id; });
    if (it == processes.end()) {
        std::cout << "[Error] Process " << id << " not found.\n";
        return false;
    }
    processes.erase(it);
    std::cout << "[OK] Process " << id << " deleted.\n";
    return true;
}

bool ProcessManager::modifyProcess(const std::string& id, int newArrival, int newBurst,
                                   bool updatePriority, int newPriority) {
    for (auto& p : processes) {
        if (p.id == id) {
            p.arrivalTime = newArrival;
            p.burstTime = newBurst;
            p.remainingTime = newBurst;
            if (updatePriority) {
                p.priority = newPriority;
            }
            std::cout << "[OK] Process " << id
                      << " updated (AT = " << p.arrivalTime
                      << ", BT = " << p.burstTime
                      << ", Priority = " << p.priority << ")\n";
            return true;
        }
    }
    std::cout << "[Error] Process " << id << " not found.\n";
    return false;
}

void ProcessManager::displayProcesses() const {
    if (processes.empty()) {
        std::cout << "[Info] No processes registered yet.\n";
        return;
    }

    std::cout << "\n+---------+--------------+------------+----------+\n";
    std::cout << "| Process | Arrival Time | Burst Time | Priority |\n";
    std::cout << "+---------+--------------+------------+----------+\n";
    for (const auto& p : processes) {
        std::cout << "| " << std::setw(7) << std::left << p.id
                  << " | " << std::setw(12) << p.arrivalTime
                  << " | " << std::setw(10) << p.burstTime
                  << " | " << std::setw(8) << p.priority << " |\n";
    }
    std::cout << "+---------+--------------+------------+----------+\n\n";
}

const std::vector<Process>& ProcessManager::getProcesses() const {
    return processes;
}

void ProcessManager::resetMetrics() {
    for (auto& p : processes) {
        p.remainingTime = p.burstTime;
        p.completionTime = 0;
        p.turnaroundTime = 0;
        p.waitingTime = 0;
    }
}