import numpy as np
import matplotlib.pyplot as plt

x = np.linspace(0, 10, 100)

f1 = -x*np.exp(-x/2)
f2 = np.sin(np.pi*x) + 2*np.cos(2*np.pi*x) + 3*np.sin(2*np.pi*x)*np.exp(-x/2)
f3 = np.where(x > 2, 2*x*np.exp(-x), np.nan)

plt.plot(x, f1, label='f1')
plt.plot(x, f2, label='f2')
plt.plot(x, f3, label='f3')

plt.show()

fig, ax =plt.subplots(3, 1, figsize=(8, 12)) 
ax[0].plot(x, f1, label='f1')
ax[1].plot(x, f2, label='f2')
ax[2].plot(x, f3, label='f3')

for a in ax:
    plt.show()

