#ifndef BANKER_H
#define BANKER_H

#include <vector>
#include <string>

class Banker {
private:
    int numProcesses;
    int numResources;
    std::vector<int> available;
    std::vector<std::vector<int>> maxNeed;
    std::vector<std::vector<int>> allocation;
    std::vector<std::vector<int>> need;

    void calculateNeed();
    bool isLessOrEqual(const std::vector<int>& a, const std::vector<int>& b) const;

public:
    Banker();
    Banker(int processes,
           int resources,
           const std::vector<int>& avail,
           const std::vector<std::vector<int>>& maxMat,
           const std::vector<std::vector<int>>& allocMat);

    bool setState(int processes,
                  int resources,
                  const std::vector<int>& avail,
                  const std::vector<std::vector<int>>& maxMat,
                  const std::vector<std::vector<int>>& allocMat,
                  std::string& errorMsg);

    bool hasState() const;
    void displayTables() const;
    bool checkSafeState(std::vector<int>& safeSequence) const;
    void runSafetyReport() const;
    void handleResourceRequest(int processIndex, const std::vector<int>& request);
};

#endif