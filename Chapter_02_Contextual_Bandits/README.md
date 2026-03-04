# Contextual Gradient-Bandit

This project is based on Exercise 2.6 and Section 2.7 from the book *Reinforcement Learning: An Introduction* by Sutton & Barto. The objective is to solve a Contextual Bandit (Associative Search) problem using a contextual version of the Gradient-Bandit algorithm. 

The environment simulates a machine with two possible states (Case A and Case B) and two possible actions. At each time step, the environment randomly selects a state with a 50% probability and presents it to the agent. The rewards follow a Bernoulli distribution:
* **Case A:** Action 1 has a 10% chance of success (+1 reward). Action 2 has a 20% chance of success. (Optimal: Action 2)
* **Case B:** Action 1 has a 90% chance of success (+1 reward). Action 2 has a 80% chance of success. (Optimal: Action 1)

To solve this, the agent maintains a numerical preference matrix for each state-action pair. It selects actions using a soft-max distribution and updates its preferences via gradient ascent. A contextual baseline (the average reward for each specific state) was implemented to reduce variance and stabilize the learning process.

## Hyperparameters and Results
1. The training was averaged over 10,000 independent runs to ensure statistical significance.
2. Each run consisted of 10,000 episodes (steps).
3. The step-size parameter, `alpha`, was fixed at 0.1 during the entire training.

The training was successful. The agent learned the optimal state-to-action mapping, and the average reward converged to the mathematical limit of 0.55 (the exact average between the 0.9 success rate of Case B and the 0.2 success rate of Case A).

![Learning Curve](learning_curve.png)

## How to Run
To compile and run the project, use the following commands in your terminal:
```bash
g++ main.cpp environment.cpp agent.cpp -o run
./run
```