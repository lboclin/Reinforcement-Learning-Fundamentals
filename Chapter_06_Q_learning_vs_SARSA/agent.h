#pragma once

#include <iostream>
#include <vector>
#include <map>
#include <utility>
#include <random>
#include <cmath>

class Agent {
private:
    double epsilon;
    std::map<std::pair<int, int>, std::vector<double>> q_table;

    std::mt19937 rng;
    std::uniform_real_distribution<double> dist;

public:
    Agent(double epsilon_input);
    int choose_action(std::pair<int, int>);
    void q_learning(std::pair<int, int> s0, int a0, double r0, std::pair<int, int> s1);
    int sarsa(std::pair<int, int> s0, int a0, double r0, std::pair<int, int> s1);\
    std::vector<double> get_q_values(int r, int c) const {
        return q_table.at({r, c});
    }
};