#include "agent.h"

Agent::Agent(double epsilon_input) : dist(0.0, 1.0){
    std::random_device rd;
    rng = std::mt19937(rd());

    epsilon = epsilon_input;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 12; j++) {
            q_table[{i, j}] = {0, 0, 0, 0};
        }
    }
}

int Agent::choose_action(std::pair<int, int> loc) {
    double random_value = dist(rng);

    if (random_value > epsilon) {
        auto it = std::max_element(q_table[{loc.first, loc.second}].begin(), q_table[{loc.first, loc.second}].end());
        return std::distance(q_table[{loc.first, loc.second}].begin(), it);
    } else {
        random_value = dist(rng);
        if (random_value < 0.25) return 0;
        if (random_value < 0.50) return 1;
        if (random_value < 0.75) return 2;
        return 3;
    }
}

void Agent::q_learning(std::pair<int, int> s0, int a0, double r0, std::pair<int, int> s1) {
    double max_q_s1 = -1e9;
    for (int i = 0; i < 4; i++) {
        if (q_table[s1][i] > max_q_s1) {
            max_q_s1 = q_table[s1][i];
        }
    }
    q_table[s0][a0] += 0.1*(r0 + max_q_s1 - q_table[s0][a0]); 
}

int Agent::sarsa(std::pair<int, int> s0, int a0, double r0, std::pair<int, int> s1) {
    int a1 = choose_action(s1);
    q_table[s0][a0] += 0.1*(r0 + q_table[s1][a1] - q_table[s0][a0]); 

    return a1;
}

