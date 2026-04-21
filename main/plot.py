import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

data = np.loadtxt("data.csv", delimiter=",")

time = data[:, 0]
T = data[:, 1:]

N = T.shape[1]
x = np.linspace(0, 1.0, N)

fig, ax = plt.subplots()
line, = ax.plot(x, T[0])

ax.set_ylim(20, 100)

def update(frame):
    line.set_ydata(T[frame])
    ax.set_title(f"Time = {time[frame]:.3f}")
    return line,

ani = FuncAnimation(fig, update, frames=len(time), interval=50)
plt.show()