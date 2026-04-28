import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

# -------- LOAD DATA --------
data = np.loadtxt("cool.csv", delimiter=",")

time = data[:, 0]
T = data[:, 1:]

# -------- GRID --------
N = T.shape[1]
L = 1.0
x = np.linspace(0, L, N)

# -------- PLOT SETUP --------
fig, ax = plt.subplots()
line, = ax.plot(x, T[0])

ax.set_xlabel("x")
ax.set_ylabel("Temperature")
ax.set_title("1D Solidification")

ax.set_ylim(np.min(T), np.max(T))

# -------- UPDATE FUNCTION --------
def update(frame):
    line.set_ydata(T[frame])
    ax.set_title(f"Time = {time[frame]:.4f}")
    return line,

# -------- ANIMATION --------
ani = FuncAnimation(fig, update, frames=len(time), interval=30)

# -------- SAVE ANIMATION --------
#ani.save("solidification.gif", writer="pillow", fps=30)
ani.save("solidification.mp4", fps=30, dpi=200)

plt.show()