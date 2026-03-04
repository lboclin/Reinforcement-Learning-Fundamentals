#pragma once

#include <iostream>
#include <vector>
#include <random>
#include <tuple>

class Environment {
private:
    int num_states;
    int num_actions;
    int state;
    
    std::mt19937 rng;
    std::uniform_real_distribution<double> dist;

public:
    Environment(int num_of_states, int num_of_actions);
    double step(int action);
    int get_state();
};