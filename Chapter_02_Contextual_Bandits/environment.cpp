#include "environment.h"

using namespace std;

Environment::Environment(int num_of_states, int num_of_actions) : dist(0.0, 1.0) {
    num_states = num_of_states;
    num_actions = num_of_actions;

    random_device rd;
    rng = mt19937(rd());

    double random_value = dist(rng);
    if (random_value < 0.5) {
        state = 0;
    } else {
        state = 1;
    }

}

double Environment::step(int action) {
    double random_value;
    double reward;
    if (state == 0) {
        random_value = dist(rng);
        if (action == 0 and random_value < 0.1) {
            reward = 1.0;
        } else if (action == 1 and random_value < 0.2) {
            reward = 1.0;
        } else {
            reward = 0.0;
        }
    } else if (state == 1) {
        random_value = dist(rng);
        if (action == 0 and random_value < 0.9) {
            reward = 1.0;
        } else if (action == 1 and random_value < 0.8) {
            reward = 1.0;
        } else {
            reward = 0.0;
        }
    }

    // Change to next state
    random_value = dist(rng);
    if (random_value < 0.5) state = 0;
    else state = 1;

    return reward; 
}

int Environment::get_state() {
    return state;
}