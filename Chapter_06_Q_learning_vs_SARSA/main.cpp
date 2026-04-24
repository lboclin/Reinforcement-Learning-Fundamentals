#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include "agent.h"
#include "environment.h"

int get_optimal_action(int r, int c) {
    if (r == 3 && c == 0) return 1; 
    if (r == 2 && c < 11) return 2;  
    if (r == 2 && c == 11) return 3; 
    if (r < 2) return 3;             
    return 2; 
}

void save_q_table(const Agent& agent, std::string filename) {
    std::ofstream file(filename);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 12; j++) {
            std::vector<double> q_values = agent.get_q_values(i, j);
            file << i << "," << j;
            for (double q : q_values) file << "," << q;
            file << "\n";
        }
    }
    file.close();
}

void run_experiment(std::string algo_name, double penalty, int episodes) {
    Environment env(penalty);
    Agent agent(0.1); 
    
    std::ofstream results("results_" + algo_name + "_" + std::to_string((int)penalty) + ".csv");
    results << "episode,reward,optimal_actions_pct\n";

    for (int e = 0; e < episodes; ++e) {
        env.reset();
        double total_reward = 0;
        int total_steps = 0;
        int optimal_steps = 0;

        std::pair<int, int> s0 = env.get_loc();
        int a0 = agent.choose_action(s0);

        while (!env.is_terminated()) {
            if (a0 == get_optimal_action(s0.first, s0.second)) {
                optimal_steps++;
            }

            double r = env.step(a0);
            std::pair<int, int> s1 = env.get_loc();
            total_reward += r;
            total_steps++;

            if (algo_name == "q_learning") {
                agent.q_learning(s0, a0, r, s1);
                s0 = s1;
                a0 = agent.choose_action(s0);
            } else {
                int a1 = agent.sarsa(s0, a0, r, s1);
                s0 = s1;
                a0 = a1;
            }
        }

        double opt_pct = (double)optimal_steps / total_steps;
        results << e << "," << total_reward << "," << opt_pct << "\n";
    }
    
    save_q_table(agent, "q_table_" + algo_name + "_" + std::to_string((int)penalty) + ".csv");
    results.close();
}

int main() {
    std::vector<double> penalties = {-10, -100, -1000};
    
    for (double p : penalties) {
        std::cout << "Running Sarsa with penalty: " << p << std::endl;
        run_experiment("sarsa", p, 500);
        
        std::cout << "Running Q-Learning with penalty: " << p << std::endl;
        run_experiment("q_learning", p, 500);
    }
    return 0;
}