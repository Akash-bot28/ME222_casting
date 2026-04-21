import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

# Load new data
data = np.loadtxt("solidification.csv", delimiter=",")

time = data[:, 0]
T = data[:, 1:]

N = T.shape[1]
L = 1.0   # keep same domain as solver
x = np.linspace(0, L, N)

fig, ax = plt.subplots()
line, = ax.plot(x, T[0], lw=2)

ax.set_xlabel("x")
ax.set_ylabel("Temperature")
ax.set_ylim(np.min(T), np.max(T))

def update(frame):
    line.set_ydata(T[frame])
    ax.set_title(f"Time = {time[frame]:.4f}")
    return line,

ani = FuncAnimation(fig, update, frames=len(time), interval=50)
plt.show()