#include "agent.h"
using namespace std;

Agent::Agent(int num_of_states, int num_of_actions, double alpha_param) : rng(std::random_device{}()) {
    num_states = num_of_states;
    num_actions = num_of_actions;
    alpha = alpha_param;

    preferences.assign(num_states, vector<double>(num_actions, 0.0));
    policy.assign(num_states, vector<double>(num_actions, 1.0/num_actions));
    baselines.assign(num_states, 0.0);
    state_counter.assign(num_states, 0);
}

int Agent::choose_action(int state) {
    discrete_distribution<int> d(policy[state].begin(), policy[state].end());
    return d(rng);
}

void Agent::learn(int state, int action, double reward) {
    // Atualize the preferences
    preferences[state][action] += alpha*(reward - baselines[state])*(1-policy[state][action]);

    for (int a = 0; a < num_actions; a++) {
        if (a != action) {
            preferences[state][a] -= alpha*(reward-baselines[state])*policy[state][a];
        }
    }

    // Atualize the specific state baseline
    state_counter[state]++;
    baselines[state] += (reward-baselines[state])/state_counter[state];

    // Atualize the policy according to the new preferences
    double sum_exp = 0.0;
    for (int a = 0; a < num_actions; a++) {
        policy[state][a] = exp(preferences[state][a]);
        sum_exp += policy[state][a];
    }
    for (int a = 0; a < num_actions; a++) {
        policy[state][a] /= sum_exp;
    }
}