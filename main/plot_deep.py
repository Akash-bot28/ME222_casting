import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

# Load data
data = np.loadtxt("solidification.csv", delimiter=",", skiprows=1)
time = data[:, 0]
T = data[:, 1:-2]  # Exclude s1 and s2 columns
x = np.linspace(0, 1.0, T.shape[1])

# Plot
fig, ax = plt.subplots()
line, = ax.plot(x, T[0])
ax.set_xlabel("x (m)")
ax.set_ylabel("T (K)")
ax.set_ylim(250, np.max(T))
ax.axhline(y=600.65, color='r', linestyle='--', alpha=0.5)  # Melting point

def update(frame):
    line.set_ydata(T[frame])
    ax.set_title(f"t = {time[frame]:.1f} s")
    return line,

ani = FuncAnimation(fig, update, frames=len(time), interval=50)
plt.show()