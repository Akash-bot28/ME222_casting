import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

# Load data
cool_data = np.loadtxt("cool.csv", delimiter=",", skiprows=1)
time = cool_data[:, 0]
T = cool_data[:, 1:]

interface_data = np.loadtxt("interface.csv", delimiter=",", skiprows=1)
s1 = interface_data[:, 1]
s2 = interface_data[:, 2]

x = np.linspace(0, 1.0, T.shape[1])

# Setup plot
fig, ax = plt.subplots()
temp_line, = ax.plot(x, T[0], 'b-')
left_line = ax.axvline(x=s1[0], color='r')
right_line = ax.axvline(x=s2[0], color='r')

ax.set_xlim(0, 1)
ax.set_ylim(250, np.max(T))
ax.set_xlabel("Position (m)")
ax.set_ylabel("Temperature (K)")
ax.axhline(y=600.65, color='r', linestyle='--', alpha=0.5)

def update(frame):
    temp_line.set_ydata(T[frame])
    left_line.set_xdata([s1[frame], s1[frame]])
    right_line.set_xdata([s2[frame], s2[frame]])
    ax.set_title(f"t = {time[frame]:.1f} s, s1={s1[frame]:.2f}, s2={s2[frame]:.2f}")
    return temp_line, left_line, right_line

ani = FuncAnimation(fig, update, frames=len(time), interval=50)
plt.show()