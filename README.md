# Reinforcement Learning Fundamentals

This repository contains a collection of projects developed during my studies of the textbook *"Reinforcement Learning: An Introduction"* by Richard S. Sutton and Andrew G. Barto.

The core objective of this repository is educational. To ensure a deep, mathematical, and practical understanding of Reinforcement Learning concepts, **all algorithms and environments in this repository were implemented entirely from scratch in C++**.

## Repository Structure

### [Chapter 01: Tic-Tac-Toe with TD Learning](./Chapter_01_TicTacToe)
An implementation of a Reinforcement Learning agent capable of playing Tic-Tac-Toe. The agent learns optimal strategies through self-play using Temporal Difference (TD) learning and a tabular method to evaluate game states.

### [Chapter 02: Contextual Bandits](./Chapter_02_Contextual_Bandits)
An exploration of the exploration-exploitation dilemma. This project implements a Contextual Bandits environment and solves it using a contextual version of the Gradient-Bandit algorithm, tracking action preferences through gradient ascent and soft-max distributions.

### [Chapter 06: Q-Learning vs SARSA (Cliff Walking)](./Chapter_06_Cliff_Walking)
A comparative analysis of On-policy and Off-policy Temporal-Difference (TD) control. This project implements the "Cliff Walking" gridworld to demonstrate the fundamental behavioral differences between SARSA and Q-Learning. It explores how each algorithm manages the trade-off between maximizing long-term reward and mitigating the risks of exploration, especially as the magnitude of environmental penalties increases.

## Technologies Used
* **C++** (Standard Library, `<random>`, `<cmath>`)
* **Python** (Pandas, Matplotlib)

## How to Navigate
Each chapter's folder contains its own self-contained source code, compiled execution instructions, and a specific `README.md` detailing the mathematical background and the results (such as learning curves and convergence graphs) of the respective algorithms.