import numpy as np
import matplotlib.pyplot as plt
from sklearn.metrics import mean_squared_error

#FUNKCJE
def f1(x): return np.sin(x)
def f2(x): return np.sin(np.power(x, -1))
def f3(x): return np.sign(np.sin(8 * x))

functions = {
    "f1: sin(x)": f1,
    "f2: sin(1/x)": f2,
    "f3: sign(sin(8x))": f3
}

#KERNELE
def h1(x, x0, w):
    t = (x - x0) / w
    return np.where((t >= 0) & (t < 1), 1.0, 0.0)

def h2(x, x0, w):
    t = (x - x0) / w
    return np.where((t >= -0.5) & (t < 0.5), 1.0, 0.0)

def h3(x, x0, w):
    t = (x - x0) / w
    return np.maximum(1 - np.abs(t), 0.0)

def h4(x, x0, w):
    t = (x - x0) / w
    return np.sinc(t)

kernels = {"h1": h1, "h2": h2, "h3": h3, "h4": h4}

#INTERPOLACJA
def kernel_interpolate(x, y, x_new, kernel, w):
    y_new = np.zeros_like(x_new)
    for i, xi in enumerate(x_new):
        h_vals = kernel(xi, x, w)
        if np.sum(h_vals) != 0:
            y_new[i] = np.sum(y * h_vals) / np.sum(h_vals)
        else:
            y_new[i] = 0
    return y_new


N = 50
x = np.linspace(-np.pi, np.pi, N)
w = x[1] - x[0]
scales = [2, 4, 10]

for kname, kernel in kernels.items():

    fig = plt.figure(figsize=(16, 12))
    fig.suptitle(f"Interpolacja Kernel {kname}", fontsize=18)

    for r, (fname, func) in enumerate(functions.items()):
        y = func(x)

        for c, scale in enumerate(scales):
            x_new = np.linspace(-np.pi, np.pi, N * scale)
            y_interp = kernel_interpolate(x, y, x_new, kernel, w)
            y_true = func(x_new)
            mse = mean_squared_error(y_true, y_interp)

            ax = plt.subplot(3, 3, r * 3 + c + 1)

            ax.plot(x_new, y_interp, 'b.-', linewidth=1, markersize=3,label=f'Funkcja interpolowana\nMSE={mse:.6f}')
            ax.plot(x, y, 'ro', markersize=3, label=f'Funkcja oryginalna')

            ax.grid(True)
            ax.legend(fontsize=8)

            if r == 0:
                ax.set_title(f"skala ×{scale}", fontsize=12)
            if c == 0:
                ax.set_ylabel(fname, fontsize=12)

    plt.tight_layout(rect=[0, 0.03, 1, 0.95])
    plt.show()


