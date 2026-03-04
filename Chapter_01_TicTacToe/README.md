# TD Tic-Tac-Toe

This project is based on the first algorithm example in the book *Reinforcement Learning: An Introduction* by Sutton & Barto. The idea is to solve the game of Tic-Tac-Toe using an agent, Temporal Difference (TD) learning, self-play, and a tabular method to evaluate the states of the game.

The training was successful, and the agent achieved the optimal strategy in 100,000 episodes. The agent got a 100% win rate versus a random bot and a 100% tie rate playing versus itself.

The trained models were saved in two files: `agent_O_model.txt` and `agent_X_model.txt`.

## Hyperparameters
1. The `start_epsilon` was 0.4.
2. The `epsilon_decay` was 0.99995.
3. The training ran for 100,000 episodes.
4. The step-size parameter, named `alpha` in the project, was fixed at 0.1 during the entire training.

## Interesting Fact
In `agent_X_model.txt`, we can see that symmetric states have really close values:
```text
X-------- 3.65344e-06
--------X 3.50525e-06
--X------ 3.63647e-06
------X-- 3.41669e-06
```

## How to Run
To compile and run the project, use the following commands in your terminal:
```
g++ main.cpp environment.cpp agent.cpp -o run
./run
```