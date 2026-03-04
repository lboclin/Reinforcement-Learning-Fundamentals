import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv('rewards.txt', header=None, names=['Average_Reward'])

plt.figure(figsize=(10, 5))
plt.plot(df['Average_Reward'], color='blue', linewidth=2, label='Average Reward (10000 runs)')

plt.axhline(y=0.55, color='red', linestyle='--', label='Mathematical Optimal (0.55)')

plt.title('Learning Curve - Contextual Gradient-Bandit')
plt.xlabel('Episodes')
plt.ylabel('Average Reward')
plt.legend()
plt.grid(True)
plt.tight_layout()

plt.savefig('learning_curve.png', dpi=300)
plt.show()