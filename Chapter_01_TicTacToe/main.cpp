#include <iostream>
#include <vector>
#include <unordered_map>
#include <random>
#include <string>
#include <fstream>
#include "agent.h"
#include "environment.h"

using namespace std;

int solve_game(StepResult result, Agent& agent_X, Agent& agent_O, string last_X_state, string last_O_state) {
    if (result.terminated) {
        if (result.winner == 'X') {
            agent_X.receive_reward(result.next_state, 1);
            agent_O.receive_reward(result.next_state, -1);
        } else if (result.winner == 'O') {
            agent_X.receive_reward(result.next_state, -1);
            agent_O.receive_reward(result.next_state, 1);
        } else {
            agent_X.receive_reward(result.next_state, 0);
            agent_O.receive_reward(result.next_state, 0);
        }

        if (last_X_state != "---------") agent_X.change_value(last_X_state, result.next_state);
        if (last_O_state != "---------") agent_O.change_value(last_O_state, result.next_state);
        return 1;
    }
    return 0;
}


int main() {
    bool VIZUALIZE_GAMES = false;
    string MODEL_X_PATH = "agent_X_model.txt";
    string MODEL_O_PATH = "agent_O_model.txt";
    bool is_training = true;
    int num_episodes = 100000;

    Environment env;
    Agent agent_X(0.4, 0.1, false, is_training);
    Agent agent_O(0.4, 0.1, true, is_training);

    agent_X.load_model("agent_X_model.txt");
    agent_O.load_model("agent_O_model.txt");

    for (int i = 0; i < num_episodes; i++) {
        env.reset();

        string last_X_state = "---------";
        string last_O_state = "---------";

        StepResult result;

        vector<string> all_states;

        if (i%2 == 0) {
            while (1) {
                // jogada de X
                pair<string, bool> X_action = agent_X.choose_action(env.get_state());
                if (last_X_state != "---------" and X_action.second) {
                    agent_X.change_value(last_X_state, X_action.first);
                }
                
                // atualização do ambiente
                result = env.step(X_action.first);
                all_states.push_back(env.get_state());
                if (solve_game(result, agent_X, agent_O, last_X_state, last_O_state)) break;

                // atualização do ultimo estado de X
                last_X_state = X_action.first;

                // jogada de O
                pair<string, bool> O_action = agent_O.choose_action(env.get_state());
                if (last_O_state != "---------" and O_action.second) {
                    agent_O.change_value(last_O_state, O_action.first);
                }
                
                // atualização do ambiente
                result = env.step(O_action.first);
                all_states.push_back(env.get_state());
                if (solve_game(result, agent_X, agent_O, last_X_state, last_O_state)) break;
                
                // atualização do ultimo estado de O
                last_O_state = O_action.first;
            }
        } else {
            while (1) {
                // jogada de O
                pair<string, bool> O_action = agent_O.choose_action(env.get_state());
                if (last_O_state != "---------" and O_action.second) {
                    agent_O.change_value(last_O_state, O_action.first);
                }
                
                // atualização do ambiente
                result = env.step(O_action.first);
                all_states.push_back(env.get_state());
                if (solve_game(result, agent_X, agent_O, last_X_state, last_O_state)) break;

                // atualização do ultimo estado de O
                last_O_state = O_action.first;

                // jogada de X
                pair<string, bool> X_action = agent_X.choose_action(env.get_state());
                if (last_X_state != "---------" and X_action.second) {
                    agent_X.change_value(last_X_state, X_action.first);
                }
                
                // atualização do ambiente
                result = env.step(X_action.first);
                all_states.push_back(env.get_state());
                if (solve_game(result, agent_X, agent_O, last_X_state, last_O_state)) break;

                // atualização do ultimo estado de X
                last_X_state = X_action.first;
            }
        }
        
        if (VIZUALIZE_GAMES) {
            cout << "Episode " << i << endl;
            for (auto k:all_states) {
                cout << k[0] << '|' << k[1] << '|' << k[2] << "   ";
            }
            cout << '\n';
            for (auto k:all_states) {
                cout << k[3] << '|' << k[4] << '|' << k[5] << "   ";
            }
            cout << '\n';
            for (auto k:all_states) {
                cout << k[6] << '|' << k[7] << '|' << k[8] << "   ";
            }
            cout << "\n\n";
        }

        agent_X.decay_epsilon();
        agent_O.decay_epsilon();
        //agent_X.decay_alpha();
        //agent_O.decay_alpha();
    }

    // salvando tabela do agent X
    ofstream archiveX(MODEL_X_PATH);
    if (archiveX.is_open()) {
        for (auto const& [state, value] : agent_X.get_table()) {
            archiveX << state << " " << value << "\n";
        }
        archiveX.close();
    }

    // salvando tabela do agent O
    ofstream archiveO(MODEL_O_PATH);
    if (archiveO.is_open()) {
        for (auto const& [state, value] : agent_O.get_table()) {
            archiveO << state << " " << value << "\n";
        }
        archiveO.close();
    }

    cout << "Trainment concluded!\n";
}