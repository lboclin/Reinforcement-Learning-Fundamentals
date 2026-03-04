#pragma once

#include <iostream>
#include <vector>
#include <random>
#include <cmath>

class Agent {
private:
    int num_states;
    int num_actions;
    double alpha;
    
    std::vector<std::vector<double>> preferences;
    std::vector<std::vector<double>> policy;
    std::vector<double> baselines;
    std::vector<int> state_counter;

    std::mt19937 rng;

public:
    Agent(int num_of_states, int num_of_actions, double alpha_param);
    int choose_action(int state);
    void learn(int state, int action, double reward);
};