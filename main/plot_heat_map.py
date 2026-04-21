import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

data = np.loadtxt("cool.csv", delimiter=",")

time = data[:, 0]
T = data[:, 1:]

N = T.shape[1]
x = np.linspace(0, 1.0, N)

fig, ax = plt.subplots()

# Create initial heatmap (reshape to 2D for imshow)
img = ax.imshow(
    T[0].reshape(1, -1),
    cmap='inferno',     # blue (cold) -> red (hot)
    aspect='auto',
    extent=[0, 1.0, 0, 1],
    vmin=20, vmax=100    # fix color scale
)

ax.set_yticks([])  # remove useless y-axis
ax.set_xlabel("x")

cbar = plt.colorbar(img, ax=ax)
cbar.set_label("Temperature")

def update(frame):
    img.set_data(T[frame].reshape(1, -1))
    ax.set_title(f"Time = {time[frame]:.3f}")
    return [img]

ani = FuncAnimation(fig, update, frames=len(time), interval=50)

plt.show()