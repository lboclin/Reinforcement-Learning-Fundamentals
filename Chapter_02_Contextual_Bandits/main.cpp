#include "agent.h"
#include "environment.h"
#include <fstream>

using namespace std;

int main() {
    // Hyperparameters
    double alpha = 0.1;
    int num_episodes = 10000;
    int num_runs = 10000;

    
    vector<double> rewards(num_episodes, 0.0);
    
    for (int j = 0; j < num_runs; j++) {
        Agent agent(2, 2, alpha);
        Environment env(2, 2);

        for (int i = 0; i < num_episodes; i++) {
            int state = env.get_state();
            int action = agent.choose_action(state);
            double reward = env.step(action);
    
            agent.learn(state, action, reward);
    
            rewards[i] += reward;
        }
    }

    for (int i = 0; i < num_episodes; i++) rewards[i] /= num_runs;

    ofstream outfile("rewards.txt");
    if (outfile.is_open()) {
        for (auto r:rewards) {
            outfile << r << "\n";
        }
    }
    outfile.close();

    cout << "Trainment concluded! Results saved in 'rewards.txt'.\n";

}