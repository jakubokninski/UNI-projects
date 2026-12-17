import numpy as np

x = np.linspace(0, 10, 100)

f1 = -x*np.exp(-x/2)
f2 = np.sin(np.pi*x) + 2*np.cos(2*np.pi*x) + 3*np.sin(2*np.pi*x)*np.exp(-x/2)
f3 = np.where(x > 2, 2*x*np.exp(-x), np.nan)

dx = np.diff(x)

print("Dlugosc krzywej f1(x): ", np.sum(np.sqrt(dx**2 + np.diff(f1)**2)))
print("Dlugosc krzywej f2(x): ", np.sum(np.sqrt(dx**2 + np.diff(f2)**2)))
print("Dlugosc krzywej f3(x): ", np.nansum(np.sqrt(dx**2 + np.diff(f3)**2)))

