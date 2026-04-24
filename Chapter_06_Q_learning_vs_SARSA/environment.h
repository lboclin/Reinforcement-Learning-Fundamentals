#pragma once

#include <iostream>
#include <vector>
#include <string>

class Environment {
private:
    std::vector<std::vector<double>> grid;
    std::pair<int, int> loc;
    bool terminated;

public:
    Environment(double cliff_reward);
    std::pair<int, int> get_loc();
    bool is_terminated() const { return terminated; }
    void reset();
    double step(int action);
};