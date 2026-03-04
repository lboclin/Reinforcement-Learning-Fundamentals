#include "agent.h"

using namespace std;

Agent::Agent(double start_epsilon, double start_alpha, bool op, bool training) : dist(0.0, 1.0) {
    epsilon = start_epsilon;
    alpha = start_alpha;
    opponent = op;
    is_training = training;
    epsilon_decay = 0.99995;
    alpha_decay = 0.9999995;

    random_device rd;
    rng = mt19937(rd());
}


pair<string, bool> Agent::choose_action(string state) {
    vector<string> possible_states;
    for (int i = 0; i < 9; i++) {
        if (state[i] == '-') {
            string temp = state;
            if (opponent) {
                temp[i] = 'O';
            } else {
                temp[i] = 'X';
            }
            possible_states.push_back(temp);
        }
    }
    
    
    // caso caia na exploração, pula a escolha e envia false para mostrar que não deve atualizar os valores da tabela
    double random_value = dist(rng);
    if (random_value < epsilon) {
        int random_int = random_value*1000000;
        string random_action = possible_states[random_int%possible_states.size()];
        return {random_action, false};
    }
    
    double max_value = -1e9;
    string action;
    for (auto i:possible_states) {
        if (table[i] > max_value) {
            max_value = table[i];
            action = i;
        }
    }
    
    return {action, true};
}

void Agent::change_value(string state, string action) {
    if (!is_training) return;
    table[state] = table[state] + alpha*(table[action]-table[state]);
}

void Agent::receive_reward(string state, double reward) {
    table[state] = reward;
    return;
}

void Agent::decay_epsilon() {
    epsilon = epsilon * epsilon_decay;
}

void Agent::decay_alpha() {
    alpha = alpha * alpha_decay;
}

const unordered_map<string, double>& Agent::get_table() {
    return table;
}

void Agent::load_model(string path) {
    ifstream archive(path);
    string state;
    double value;

    if (archive.is_open()) {
        while (archive >> state >> value) {
            table[state] = value;
        }
        archive.close();
    }
}