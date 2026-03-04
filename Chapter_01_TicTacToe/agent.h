#pragma once

#include <iostream>
#include <vector>
#include <unordered_map>
#include <random>
#include <string>
#include <fstream>

class Agent {
private:
    std::unordered_map<std::string, double> table;
    bool opponent;  
    bool is_training;

    // Hiperparâmetros
    double epsilon;
    double alpha;
    double epsilon_decay;
    double alpha_decay;

    // Gerador de números aleatórios
    std::mt19937 rng;
    std::uniform_real_distribution<double> dist;
    
    public:
    // Construtor
    Agent(double start_epsilon, double start_alpha, bool op, bool training);
    
    // Métodos públicos
    std::pair<std::string, bool> choose_action(std::string state);
    void change_value(std::string state, std::string action);
    void receive_reward(std::string state, double reward);
    void decay_epsilon();
    void decay_alpha();
    const std::unordered_map<std::string, double>& get_table();
    void load_model(std::string path);
};