import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

# Load data
data = np.loadtxt("cool.csv", delimiter=",")

time = data[:, 0]
T = data[:, 1:]

N = T.shape[1]
L = 1.0
x = np.linspace(0, L, N)

fig, ax = plt.subplots()

# Heatmap (initial frame)
img = ax.imshow(
    np.tile(T[0], (20, 1)),   # stretch vertically
    cmap='inferno',
    aspect='auto',
    extent=[0, L, 0, 1],
    vmin=np.min(T),
    vmax=np.max(T)
)

ax.set_xlabel("x")
ax.set_yticks([])

cbar = plt.colorbar(img, ax=ax)
cbar.set_label("Temperature")

def update(frame):
    img.set_data(np.tile(T[frame], (20, 1)))
    ax.set_title(f"Time = {time[frame]:.4f}")
    return [img]

ani = FuncAnimation(fig, update, frames=len(time), interval=50)

ani.save("heat_map.gif", writer="pillow", fps=30)

plt.show()