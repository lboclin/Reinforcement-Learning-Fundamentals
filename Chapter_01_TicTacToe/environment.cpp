#include "environment.h"
using namespace std;

Environment::Environment() {
    terminated = false;
    winner = '-';
    state = "---------";
}

StepResult Environment::step(string action) {
    state = action;
    
    // loop conferindo se alguém ganhou
    for (auto i:win_positions) {
        int count_x = 0, count_o = 0;
        for (auto j:i) {
            if (state[j] == 'X') count_x++;
            else if (state[j] == 'O') count_o++;
        }
        if (count_x == 3) {
            winner = 'X';
            terminated = true;
            break;
        } else if (count_o == 3) {
            winner = 'O';
            terminated = true;
            break;
        }
    }
    
    // loop para conferir se houve empate
    if (!terminated) {
        int count = 0;
        for (auto i:state) {
            if (i != '-') count++;
        }
        if (count == 9) terminated = true;
    }

    return {state, winner, terminated};
}

void Environment::reset() {
    terminated = false;
    winner = '-';
    state = "---------";
}

string Environment::get_state() {
    return state;
}