import numpy as np
import matplotlib.pyplot as plt

size = 64
matrix = np.zeros((size, size))
cx = size//2
cy = size//2
c = 15
y, x = np.ogrid[:size, :size]
mask = (x-cx)**2 + (y-cy)**2 <= c**2
matrix[mask] = 1

plt.imshow(matrix)
plt.show()