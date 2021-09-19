#include "TaskManagerIO.h"
#include <climits>
#include <ExecWithParameter.h>
#include <vector>

class Cli : public Executable
{
private:
    std::vector<String> getValueNames(std::vector<String> &inputVector);
    uint16_t getRequestedInterval(std::vector<String> &inputVector);
    uint8_t checkFormatRequest(std::vector<String> &inputVector);
    bool checkForHelpRequest(std::vector<String> &inputVector);
    void processCommand();
    void exec() override
    {
        processCommand();
    }

public:
    void setup();
};

