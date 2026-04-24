import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import seaborn as sns
import os

os.makedirs('plotted_results', exist_ok=True)

def plot_metrics(algo_names, penalties):
    plt.figure(figsize=(14, 6))
    
    for penalty in penalties:
        for algo in algo_names:
            filename = f"results/results_{algo}_{penalty}.csv"
            try:
                df = pd.read_csv(filename)
                
                plt.subplot(1, 2, 1)
                plt.plot(df['episode'], df['reward'].rolling(window=10).mean(), label=f"{algo} (p={penalty})")
                plt.title("Recompensa Acumulada (Média Móvel 10)")
                plt.xlabel("Episódio")
                plt.ylabel("Soma de Recompensas")
                plt.legend()

                plt.subplot(1, 2, 2)
                plt.plot(df['episode'], df['optimal_actions_pct'].rolling(window=10).mean(), label=f"{algo} (p={penalty})")
                plt.title("Convergência para Política Ótima")
                plt.xlabel("Episódio")
                plt.ylabel("% de Ações Ótimas")
                plt.legend()
            except FileNotFoundError:
                print(f"Arquivo {filename} não encontrado.")

    plt.tight_layout()
    plt.savefig('plotted_results/metrics_comparison.png')
    plt.close()

def plot_policy(algo, penalty):
    filename = f"results/q_table_{algo}_{penalty}.csv"
    try:
        df = pd.read_csv(filename, header=None, names=['row', 'col', 'q0', 'q1', 'q2', 'q3'])
        
        U = np.zeros((4, 12)) 
        V = np.zeros((4, 12))
        
        action_map = {
            0: (-1, 0),  
            1: (0, 1),   
            2: (1, 0),   
            3: (0, -1)   
        }

        for _, row in df.iterrows():
            q_values = [row['q0'], row['q1'], row['q2'], row['q3']]
            best_action = np.argmax(q_values)
            dx, dy = action_map[best_action]
            U[int(row['row']), int(row['col'])] = dx
            V[int(row['row']), int(row['col'])] = dy

        plt.figure(figsize=(12, 4))
        x, y = np.meshgrid(np.arange(12), np.arange(4))
        
        plt.gca().invert_yaxis()
        
        plt.quiver(x, y, U, V, pivot='mid', color='blue', scale=20)
        
        for c in range(1, 11): plt.text(c, 3, "CLIFF", ha='center', color='red', weight='bold')
        plt.text(0, 3, "START", ha='center', weight='bold')
        plt.text(11, 3, "GOAL", ha='center', color='green', weight='bold')

        plt.title(f"Política Aprendida: {algo} (Penalidade: {penalty})")
        plt.xticks(range(12))
        plt.yticks(range(4))
        plt.grid(True, linestyle=':', alpha=0.6)
        plt.savefig(f'plotted_results/policy_{algo}_{penalty}.png')
        plt.close()

    except FileNotFoundError:
        print(f"Tabela {filename} não encontrada.")

if __name__ == "__main__":
    penalties = [-10, -100, -1000]
    algos = ["sarsa", "q_learning"]
    
    plot_metrics(algos, penalties)
    
    for p in penalties:
        for a in algos:
            plot_policy(a, p)