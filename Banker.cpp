#include "Banker.h"
#include <iostream>
#include <iomanip>

Banker::Banker() : numProcesses(0), numResources(0) {}

Banker::Banker(int processes,
               int resources,
               const std::vector<int>& avail,
               const std::vector<std::vector<int>>& maxMat,
               const std::vector<std::vector<int>>& allocMat) {
    std::string err;
    setState(processes, resources, avail, maxMat, allocMat, err);
}

void Banker::calculateNeed() {
    need.assign(numProcesses, std::vector<int>(numResources, 0));
    for (int i = 0; i < numProcesses; ++i) {
        for (int j = 0; j < numResources; ++j) {
            need[i][j] = maxNeed[i][j] - allocation[i][j];
        }
    }
}

bool Banker::isLessOrEqual(const std::vector<int>& a, const std::vector<int>& b) const {
    for (size_t j = 0; j < a.size(); ++j) {
        if (a[j] > b[j]) {
            return false;
        }
    }
    return true;
}

bool Banker::setState(int processes,
                      int resources,
                      const std::vector<int>& avail,
                      const std::vector<std::vector<int>>& maxMat,
                      const std::vector<std::vector<int>>& allocMat,
                      std::string& errorMsg) {
    if (processes <= 0 || resources <= 0) {
        errorMsg = "Processes and resources counts must be greater than 0.";
        return false;
    }
    if (static_cast<int>(avail.size()) != resources ||
        static_cast<int>(maxMat.size()) != processes ||
        static_cast<int>(allocMat.size()) != processes) {
        errorMsg = "Matrix or vector dimensions do not match processes/resources count.";
        return false;
    }

    for (int i = 0; i < processes; ++i) {
        if (static_cast<int>(maxMat[i].size()) != resources ||
            static_cast<int>(allocMat[i].size()) != resources) {
            errorMsg = "Row size does not match resources count.";
            return false;
        }
        for (int j = 0; j < resources; ++j) {
            if (avail[j] < 0 || maxMat[i][j] < 0 || allocMat[i][j] < 0) {
                errorMsg = "Values cannot be negative.";
                return false;
            }
            if (allocMat[i][j] > maxMat[i][j]) {
                errorMsg = "Allocation cannot exceed Max for process P" + std::to_string(i) + ".";
                return false;
            }
        }
    }

    numProcesses = processes;
    numResources = resources;
    available = avail;
    maxNeed = maxMat;
    allocation = allocMat;
    calculateNeed();
    return true;
}

bool Banker::hasState() const {
    return numProcesses > 0 && numResources > 0;
}

void Banker::displayTables() const {
    if (!hasState()) {
        std::cout << "[Error] Banker state is not initialized yet.\n";
        return;
    }

    std::cout << "\n--- Banker's Algorithm Tables ---\n";
    std::cout << std::left << std::setw(8) << "PID"
              << std::setw(15) << "Allocation"
              << std::setw(15) << "Max"
              << std::setw(15) << "Need" << "\n";

    for (int i = 0; i < numProcesses; ++i) {
        std::string allocStr, maxStr, needStr;
        for (int j = 0; j < numResources; ++j) {
            allocStr += std::to_string(allocation[i][j]) + (j + 1 < numResources ? " " : "");
            maxStr += std::to_string(maxNeed[i][j]) + (j + 1 < numResources ? " " : "");
            needStr += std::to_string(need[i][j]) + (j + 1 < numResources ? " " : "");
        }
        std::cout << std::left << std::setw(8) << ("P" + std::to_string(i))
                  << std::setw(15) << allocStr
                  << std::setw(15) << maxStr
                  << std::setw(15) << needStr << "\n";
    }

    std::cout << "\nAvailable: ";
    for (int j = 0; j < numResources; ++j) {
        std::cout << available[j] << (j + 1 < numResources ? " " : "");
    }
    std::cout << "\n";
}

bool Banker::checkSafeState(std::vector<int>& safeSequence) const {
    safeSequence.clear();
    std::vector<int> work = available;
    std::vector<bool> finish(numProcesses, false);

    int count = 0;
    while (count < numProcesses) {
        bool found = false;
        for (int i = 0; i < numProcesses; ++i) {
            if (!finish[i] && isLessOrEqual(need[i], work)) {
                for (int j = 0; j < numResources; ++j) {
                    work[j] += allocation[i][j];
                }
                finish[i] = true;
                safeSequence.push_back(i);
                found = true;
                ++count;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

void Banker::runSafetyReport() const {
    if (!hasState()) {
        std::cout << "[Error] Banker state is not initialized yet.\n";
        return;
    }

    displayTables();
    std::vector<int> seq;
    if (checkSafeState(seq)) {
        std::cout << "\n[SAFE STATE] System is in a safe state.\nSafe Sequence: ";
        for (size_t i = 0; i < seq.size(); ++i) {
            std::cout << "P" << seq[i] << (i + 1 < seq.size() ? " -> " : "");
        }
        std::cout << "\n";
    } else {
        std::cout << "\n[UNSAFE STATE] No safe sequence exists! Potential deadlock risk.\n";
    }
}

void Banker::handleResourceRequest(int processIndex, const std::vector<int>& request) {
    if (!hasState()) {
        std::cout << "[Error] Banker state is not initialized yet.\n";
        return;
    }
    if (processIndex < 0 || processIndex >= numProcesses) {
        std::cout << "[Error] Invalid process index.\n";
        return;
    }
    if (static_cast<int>(request.size()) != numResources) {
        std::cout << "[Error] Request vector size must match number of resources (" << numResources << ").\n";
        return;
    }
    for (int j = 0; j < numResources; ++j) {
        if (request[j] < 0) {
            std::cout << "[Error] Request values cannot be negative.\n";
            return;
        }
    }

    if (!isLessOrEqual(request, need[processIndex])) {
        std::cout << "[Denied] Process P" << processIndex << " exceeded its declared Need.\n";
        return;
    }
    if (!isLessOrEqual(request, available)) {
        std::cout << "[Wait] Resources are not currently Available for Process P" << processIndex << ".\n";
        return;
    }

    // Tentatively allocate
    std::vector<int> oldAvail = available;
    std::vector<int> oldAlloc = allocation[processIndex];
    std::vector<int> oldNeed = need[processIndex];

    for (int j = 0; j < numResources; ++j) {
        available[j] -= request[j];
        allocation[processIndex][j] += request[j];
        need[processIndex][j] -= request[j];
    }

    std::vector<int> seq;
    if (checkSafeState(seq)) {
        std::cout << "[Granted] Request for P" << processIndex << " granted. System remains SAFE.\nSafe Sequence: ";
        for (size_t i = 0; i < seq.size(); ++i) {
            std::cout << "P" << seq[i] << (i + 1 < seq.size() ? " -> " : "");
        }
        std::cout << "\n";
    } else {
        // Rollback
        available = oldAvail;
        allocation[processIndex] = oldAlloc;
        need[processIndex] = oldNeed;
        std::cout << "[Denied / Rolled Back] Granting request to P" << processIndex << " would lead to an UNSAFE state.\n";
    }
}