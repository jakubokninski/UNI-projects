import numpy as np
import matplotlib.pyplot as plt

x = np.linspace(-5, 5, 100)
y = np.linspace(-5, 5, 100)
X, Y = np.meshgrid(x, y)
f = np.sin(np.sqrt(2*X**2 + Y**2))

fig = plt.figure(figsize=(10, 5))

ax = fig.add_subplot(1, 2, 1, projection='3d')
surf = ax.plot_surface(X, Y, f, cmap='viridis', linewidth=0, antialiased=True)

ax2 = fig.add_subplot(1, 2, 2, projection='3d')
cont = ax2.contour3D(X, Y, f, 50, cmap='viridis') 

plt.show()

