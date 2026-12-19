#ifndef TERMINAL_H
#define TERMINAL_H

#include "Process.h"
#include "Scheduler.h"
#include "Banker.h"
#include <string>

class Terminal {
private:
    ProcessManager pm;
    Scheduler scheduler;
    Banker banker;
    bool running = true;

    void handleCommand(const std::string& line);
    void printHelp() const;
    static bool parseInt(const std::string& str, int& outVal);

public:
    void run();
};

#endif