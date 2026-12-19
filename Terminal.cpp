#include "Terminal.h"
#include <iostream>
#include <sstream>
#include <vector>

bool Terminal::parseInt(const std::string& str, int& outVal) {
    if (str.empty()) return false;
    size_t start = 0;
    if (str[0] == '-' || str[0] == '+') {
        if (str.size() == 1) return false;
        start = 1;
    }
    for (size_t i = start; i < str.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(str[i]))) {
            return false;
        }
    }
    try {
        outVal = std::stoi(str);
        return true;
    } catch (...) {
        return false;
    }
}

void Terminal::printHelp() const {
    std::cout << "\nAvailable Commands:\n"
              << "  add process <arrival_time> <burst_time> [priority]\n"
              << "  delete process <process_id>\n"
              << "  modify process <process_id> <new_arrival> <new_burst> [new_priority]\n"
              << "  display processes\n"
              << "  verify processes\n"
              << "  run fcfs\n"
              << "  run sjf\n"
              << "  run srtf\n"
              << "  run priority\n"
              << "  run rr <quantum>\n"
              << "  banker demo\n"
              << "  banker safe\n"
              << "  banker req <pid> <r0> <r1> ...\n"
              << "  help\n"
              << "  exit\n\n";
}

void Terminal::handleCommand(const std::string& line) {
    std::istringstream iss(line);
    std::vector<std::string> tokens;
    std::string word;
    while (iss >> word) {
        tokens.push_back(word);
    }

    if (tokens.empty()) return;

    if (tokens[0] == "exit") {
        running = false;
        std::cout << "Exiting CPU-SIM...\n";
        return;
    }

    if (tokens[0] == "help") {
        printHelp();
        return;
    }

    if (tokens[0] == "display" && tokens.size() == 2 && tokens[1] == "processes") {
        pm.displayProcesses();
        return;
    }


    if (tokens[0] == "add" && tokens.size() >= 2 && tokens[1] == "process") {
        if (tokens.size() != 4 && tokens.size() != 5) {
            std::cout << "[Error] Usage: add process <arrival_time> <burst_time> [priority]\n";
            return;
        }
        int at = 0, bt = 0, prio = 1;
        if (!parseInt(tokens[2], at) || !parseInt(tokens[3], bt)) {
            std::cout << "[Error] Arrival time and burst time must be integers.\n";
            return;
        }
        if (at < 0 || bt <= 0) {
            std::cout << "[Error] Arrival time must be >= 0 and burst time must be > 0.\n";
            return;
        }
        if (tokens.size() == 5) {
            if (!parseInt(tokens[4], prio)) {
                std::cout << "[Error] Priority must be an integer.\n";
                return;
            }
            pm.addProcess(at, bt, prio);
        } else {
            pm.addProcess(at, bt);
        }
        return;
    }

    if (tokens[0] == "delete" && tokens.size() == 3 && tokens[1] == "process") {
        pm.deleteProcess(tokens[2]);
        return;
    }

    if (tokens[0] == "modify" && tokens.size() >= 2 && tokens[1] == "process") {
        if (tokens.size() != 5 && tokens.size() != 6) {
            std::cout << "[Error] Usage: modify process <process_id> <new_arrival> <new_burst> [new_priority]\n";
            return;
        }
        int at = 0, bt = 0, prio = 1;
        if (!parseInt(tokens[3], at) || !parseInt(tokens[4], bt)) {
            std::cout << "[Error] Arrival time and burst time must be integers.\n";
            return;
        }
        if (at < 0 || bt <= 0) {
            std::cout << "[Error] Arrival time must be >= 0 and burst time must be > 0.\n";
            return;
        }
        if (tokens.size() == 6) {
            if (!parseInt(tokens[5], prio)) {
                std::cout << "[Error] Priority must be an integer.\n";
                return;
            }
            pm.modifyProcess(tokens[2], at, bt, true, prio);
        } else {
            pm.modifyProcess(tokens[2], at, bt, false);
        }
        return;
    }

    if (tokens[0] == "run") {
        const auto& procs = pm.getProcesses();
        if (procs.empty()) {
            std::cout << "[Error] No processes available. Add processes first.\n";
            return;
        }

        if (tokens.size() == 2 && tokens[1] == "fcfs") {
            auto report = scheduler.runFCFS(procs);
            Scheduler::printReport(report);
            return;
        }

        if (tokens.size() == 2 && tokens[1] == "sjf") {
            auto report = scheduler.runSJF(procs);
            Scheduler::printReport(report);
            return;
        }

        if (tokens.size() == 2 && tokens[1] == "srtf") {
            auto report = scheduler.runSRTF(procs);
            Scheduler::printReport(report);
            return;
        }

        if (tokens.size() == 2 && tokens[1] == "priority") {
            auto report = scheduler.runPriority(procs);
            Scheduler::printReport(report);
            return;
        }

        if (tokens.size() == 3 && tokens[1] == "rr") {
            int quantum = 0;
            if (!parseInt(tokens[2], quantum) || quantum <= 0) {
                std::cout << "[Error] Quantum must be a positive integer. Example: run rr 2\n";
                return;
            }
            auto report = scheduler.runRR(procs, quantum);
            Scheduler::printReport(report);
            return;
        }

        std::cout << "[Error] Usage: run <fcfs|sjf|srtf|priority|rr <quantum>>\n";
        return;
    }

    if (tokens[0] == "banker") {
        if (tokens.size() == 2 && tokens[1] == "demo") {
            std::vector<int> avail = {3, 3, 2};
            std::vector<std::vector<int>> maxMat = {
                {7, 5, 3},
                {3, 2, 2},
                {9, 0, 2},
                {2, 2, 2},
                {4, 3, 3}
            };
            std::vector<std::vector<int>> allocMat = {
                {0, 1, 0},
                {2, 0, 0},
                {3, 0, 2},
                {2, 1, 1},
                {0, 0, 2}
            };
            std::string err;
            if (banker.setState(5, 3, avail, maxMat, allocMat, err)) {
                std::cout << "[OK] Banker demo state loaded (5 processes P0-P4, 3 resources).\n";
                banker.runSafetyReport();
            } else {
                std::cout << "[Error] " << err << "\n";
            }
            return;
        }

        if (tokens.size() == 2 && tokens[1] == "safe") {
            banker.runSafetyReport();
            return;
        }

        if (tokens.size() >= 3 && tokens[1] == "req") {
            int pid = 0;
            if (!parseInt(tokens[2], pid)) {
                std::cout << "[Error] Process index must be an integer.\n";
                return;
            }
            std::vector<int> req;
            for (size_t i = 3; i < tokens.size(); ++i) {
                int val = 0;
                if (!parseInt(tokens[i], val)) {
                    std::cout << "[Error] Resource request values must be integers.\n";
                    return;
                }
                req.push_back(val);
            }
            banker.handleResourceRequest(pid, req);
            return;
        }

        std::cout << "[Error] Usage: banker <demo|safe|req <pid> <r0> <r1> ...>\n";
        return;
    }

    std::cout << "[Error] Unknown or invalid command. Type 'help' to see available commands.\n";
}

void Terminal::run() {
    std::cout << "=== Interactive CPU Scheduling Simulator ===\n";
    std::cout << "Type 'help' for commands or 'exit' to quit.\n\n";

    std::string line;
    while (running) {
        std::cout << "CPU-SIM> ";
        if (!std::getline(std::cin, line)) {
            break;
        }
        handleCommand(line);
    }
}