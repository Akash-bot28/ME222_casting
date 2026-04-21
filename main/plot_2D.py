import numpy as np
import matplotlib.pyplot as plt

data = np.loadtxt("data2D.csv", delimiter=",")

t = data[:,0]
x = data[:,1].astype(int)
y = data[:,2].astype(int)
T = data[:,3]

Nx = int(np.max(x)) + 1
Ny = int(np.max(y)) + 1

unique_times = np.unique(t)

plt.figure()

for time in unique_times:

    mask = np.isclose(t, time)

    x_t = x[mask]
    y_t = y[mask]
    T_t = T[mask]

    T_grid = np.zeros((Nx, Ny))

    for i in range(len(T_t)):
        T_grid[x_t[i], y_t[i]] = T_t[i]

    plt.clf()
    plt.imshow(T_grid.T, origin='lower', cmap='coolwarm', vmin=20, vmax=100)
    plt.title(f"t = {time:.3f}")
    plt.colorbar()

    plt.pause(0.05)

plt.show()