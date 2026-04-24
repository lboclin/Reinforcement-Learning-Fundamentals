# Q-Learning Vs SARSA (The Cliff Walking)

This project is based on Example 6.6 from the book *Reinforcement Learning: An Introduction* by Sutton & Barto. The primary objective is to conduct a comparative analysis between On-policy (SARSA) and Off-policy (Q-Learning) algorithms in a classic Gridworld environment known as "The Cliff" (Cliff Walking).

The experiment focuses on how the magnitude of the cliff penalty influences the agent's route choice and learning speed.

## The Environment (Gridworld)
The environment consists of a 4x12 tabular grid:
* **Start State:** Bottom-left corner, at coordinates (3,0).
* **Goal State:** Bottom-right corner, at coordinates (3,11).
* **The Cliff:** All cells in the bottom row between the Start and the Goal.
* **Rewards:** -1 for each normal transition or edge collision. Falling into the cliff results in a variable penalty and the immediate end of the episode (as per this project's modeling).

## Algorithms Implemented
1. **Q-Learning (Off-policy):** Updates the current state-action value using the maximum possible value of the next state, effectively ignoring the exploration policy ($\epsilon$-greedy) during the bootstrapping process.
2. **SARSA (On-policy):** Updates the state-action value based on the actual action taken by the current policy, thus accounting for the risks associated with exploration.

## Hypotheses and Results
The experimental results confirm the central hypothesis:
* **Convergence vs. Performance:** **Q-Learning** converges to the theoretical optimal policy (walking right along the edge of the cliff) significantly faster than **SARSA**. However, because it is bold and suffers from frequent falls during exploration, Q-Learning receives much lower cumulative rewards during training.
* **The Path of Fear:** It was observed that the higher the cliff penalty, the greater the distance **SARSA** maintains from the abyss. While Q-Learning always maintains the same edge-hugging policy, SARSA chooses longer, safer paths in the upper rows as the punishment increases.
* **The -10 Penalty Anomaly:** An interesting modeling detail was noted with the -10 penalty. Since the safe path to the goal requires more than 10 steps (accumulating a cost greater than -10), both agents learned to jump into the cliff on their very first move. For the agent, immediate "suicide" became the optimal action to minimize the total loss in the episode.

![Metrics Comparison](plotted_results/metrics_comparison.png)

## How to Run
To compile and run the simulation in C++:
```bash
g++ main.cpp environment.cpp agent.cpp -o run
./run
```
To generate graphs and visualizations of the learned policies:
```bash
python plot_results.py
```