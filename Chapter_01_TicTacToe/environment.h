#pragma once

#include <iostream>
#include <vector>
#include <string>

struct StepResult {
    std::string next_state;
    char winner;
    bool terminated;
};

class Environment {
private:
    std::vector<std::vector<int>> win_positions = {{0,1,2}, {3,4,5}, {6,7,8}, {0,3,6}, {1,4,7}, {2,5,8}, {0,4,8}, {2,4,6}};
    bool terminated;
    char winner;
    std::string state;

public:
    Environment();
    StepResult step(std::string action);
    void reset();
    std::string get_state();
};