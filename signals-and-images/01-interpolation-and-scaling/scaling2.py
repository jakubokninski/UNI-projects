import numpy as np
import matplotlib.pyplot as plt
from sklearn.metrics import mean_squared_error
from PIL import Image

#WYBRANE KERNELE (h3 i h4)

def h3(x, x0, w):
    t = (x - x0) / w
    return np.maximum(1 - np.abs(t), 0.0)

def h4(x, x0, w):
    t = (x - x0) / w
    return np.sinc(t)

#INTERPOLACJA 1D

def kernel_interpolate(x, y, x_new, kernel, w):
    y_new = np.zeros_like(x_new)
    for i, xi in enumerate(x_new):
        h_vals = kernel(xi, x, w)
        if np.sum(h_vals) != 0:
            y_new[i] = np.sum(y * h_vals) / np.sum(h_vals)
        else:
            y_new[i] = 0
    return y_new

#INTERPOLACJA 2D
def interpolate_2d(image, scale, kernel):
    h, w_img = image.shape
    new_h = int(h * scale)
    new_w = int(w_img * scale)


    x_old = np.linspace(0, 1, w_img)
    y_old = np.linspace(0, 1, h)

    x_new = np.linspace(0, 1, new_w)
    y_new = np.linspace(0, 1, new_h)

    #INTERPOLACJA W POZIOMIE
    temp = np.zeros((h, new_w))
    w = x_old[1] - x_old[0]

    for i in range(h):
        temp[i] = kernel_interpolate(x_old, image[i], x_new, kernel, w)

    #INTERPOLACJA W PIONIE
    output = np.zeros((new_h, new_w))
    w = y_old[1] - y_old[0]

    for j in range(new_w):
        col = temp[:, j]
        output[:, j] = kernel_interpolate(y_old, col, y_new, kernel, w)

    return output

#POMNIEJSZANIE
def downscale_mean(image, factor):
    h, w = image.shape
    new_h = h // factor
    new_w = w // factor

    result = np.zeros((new_h, new_w))

    for i in range(new_h):
        for j in range(new_w):
            block = image[i*factor:(i+1)*factor, j*factor:(j+1)*factor]
            result[i, j] = np.mean(block)

    return result

#TEST

img = Image.open("sample.png").convert("L")
img = np.array(img, dtype=np.float32) / 255.0

scale_down = 2  
scale_up = 2      

down = downscale_mean(img, scale_down)

up_h3 = interpolate_2d(down, scale_up, h3)
up_h4 = interpolate_2d(down, scale_up, h4)

up_h3 = up_h3[:img.shape[0], :img.shape[1]]
up_h4 = up_h4[:img.shape[0], :img.shape[1]]

#MSE
mse_h3 = mean_squared_error(img.flatten(), up_h3.flatten())
mse_h4 = mean_squared_error(img.flatten(), up_h4.flatten())

print("MSE (h3):", mse_h3)
print("MSE (h4):", mse_h4)


plt.figure(figsize=(14, 10))

plt.subplot(2,2,1)
plt.title("Oryginał")
plt.imshow(img, cmap='gray')
plt.axis('off')

plt.subplot(2,2,2)
plt.title("Pomniejszony x2")
plt.imshow(down, cmap='gray')
plt.axis('off')

plt.subplot(2,2,3)
plt.title(f"Powiększony (h3)\nMSE={mse_h3:.6f}")
plt.imshow(up_h3, cmap='gray')
plt.axis('off')

plt.subplot(2,2,4)
plt.title(f"Powiększony (h4)\nMSE={mse_h4:.6f}")
plt.imshow(up_h4, cmap='gray')
plt.axis('off')

plt.tight_layout()
plt.show()
