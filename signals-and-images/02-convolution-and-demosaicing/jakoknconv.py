import numpy as np
import matplotlib.pyplot as plt
from scipy.signal import convolve2d
from skimage import data
from skimage.color import rgb2gray
from skimage.util import img_as_float

#KERNELE

kernel_edge = {
    "Sobel X": np.array([[1, 0, -1], [2, 0, -2], [1, 0, -1]]),
    "Sobel Y": np.array([[1, 2, 1], [0, 0, 0], [-1, -2, -1]]),
    "Laplace": np.array([[0, 1, 0], [1, -4, 1], [0, 1, 0]])
}

kernel_blur = {
    "Box Blur": np.ones((3, 3)) / 9.0,
    "Gaussian": (1/16) * np.array([[1, 2, 1], [1, 4, 1], [1, 2, 1]])
}

kernel_sharpen = {
    "Sharpen": np.array([[0, -1, 0], [-1, 5, -1], [0, -1, 0]])
}

#KERNEL DO DODATKOWYCH FILTROW
kernel_bonus = {
    "Prewitt X": np.array([[1, 0, -1], [1, 0, -1], [1, 0, -1]]),
    "Prewitt Y": np.array([[1, 1, 1], [0, 0, 0], [-1, -1, -1]]),
    "Scharr X": np.array([[3, 0, -3], [10, 0, -10], [3, 0, -3]]),
    "Scharr Y": np.array([[3, 10, 3], [0, 0, 0], [-3, -10, -3]])
}

#FUNKCJE
def apply_convolution(image, kernel):
    result = convolve2d(image, kernel, mode='same', boundary='fill', fillvalue=0)
    return result 

def create_bayer_mosaic(image_rgb):
    h, w, _ = image_rgb.shape
    mosaic = np.zeros((h, w))
    mosaic[0::2, 0::2] = image_rgb[0::2, 0::2, 0] # R
    mosaic[0::2, 1::2] = image_rgb[0::2, 1::2, 1] # G
    mosaic[1::2, 0::2] = image_rgb[1::2, 0::2, 1] # G
    mosaic[1::2, 1::2] = image_rgb[1::2, 1::2, 2] # B
    return mosaic

def demosaic_convolution(mosaic):
    h, w = mosaic.shape
    R_mask = np.zeros((h, w)); R_mask[0::2, 0::2] = 1
    G_mask = np.zeros((h, w)); G_mask[0::2, 1::2] = 1; G_mask[1::2, 0::2] = 1
    B_mask = np.zeros((h, w)); B_mask[1::2, 1::2] = 1
    
    kernel_base = np.array([[1, 2, 1], [2, 4, 2], [1, 2, 1]]) / 4.0
    kernel_RB = kernel_base 
    kernel_G = kernel_base * 0.5 
    
    R_full = convolve2d(mosaic * R_mask, kernel_RB, mode='same', boundary='symm')
    G_full = convolve2d(mosaic * G_mask, kernel_G, mode='same', boundary='symm')
    B_full = convolve2d(mosaic * B_mask, kernel_RB, mode='same', boundary='symm')
    
    return np.dstack((R_full, G_full, B_full))

original_img = img_as_float(data.astronaut())
gray_img = rgb2gray(original_img)

#DEMOZAIKA
mosaic_img = create_bayer_mosaic(original_img)
demosaiced_img = demosaic_convolution(mosaic_img)

fig1 = plt.figure(figsize=(12, 5))
fig1.suptitle("DEMOZAIKOWANIE", fontsize=16)

plt.subplot(1, 3, 1); plt.imshow(original_img); plt.title("Oryginał"); plt.axis('off')
plt.subplot(1, 3, 2); plt.imshow(mosaic_img[:100, :100], cmap='gray'); plt.title("Mozaika (Zoom)"); plt.axis('off')
plt.subplot(1, 3, 3); plt.imshow(np.clip(demosaiced_img, 0, 1)); plt.title("Wynik"); plt.axis('off')


#ROZMYCIE
fig2 = plt.figure(figsize=(12, 5))
fig2.suptitle("ROZMYCIE", fontsize=16)

plt.subplot(1, 3, 1); plt.imshow(gray_img, cmap='gray'); plt.title("Oryginał"); plt.axis('off')
i = 2
for name, kernel in kernel_blur.items():
    res = np.clip(apply_convolution(gray_img, kernel), 0, 1)
    plt.subplot(1, 3, i); plt.imshow(res, cmap='gray'); plt.title(name); plt.axis('off')
    i += 1


#WYKRYWANIE KRAWEDZI
fig3 = plt.figure(figsize=(14, 5))
fig3.suptitle("WYKRYWANIE KRAWEDZI", fontsize=16)

plt.subplot(1, 4, 1); plt.imshow(gray_img, cmap='gray'); plt.title("Oryginał"); plt.axis('off')
i = 2
for name, kernel in kernel_edge.items():
    res = np.abs(apply_convolution(gray_img, kernel))
    plt.subplot(1, 4, i); plt.imshow(res, cmap='gray'); plt.title(name); plt.axis('off')
    i += 1


#WYOSTRZANIE
fig4 = plt.figure(figsize=(10, 5))
fig4.suptitle("Zadanie 4: Wyostrzanie", fontsize=16)

plt.subplot(1, 2, 1); plt.imshow(gray_img, cmap='gray'); plt.title("Oryginał"); plt.axis('off')
res_sharpen = np.clip(apply_convolution(gray_img, kernel_sharpen["Sharpen"]), 0, 1)
plt.subplot(1, 2, 2); plt.imshow(res_sharpen, cmap='gray'); plt.title("Wyostrzone"); plt.axis('off')


#ZADANIA DODATKOWE
fig5 = plt.figure(figsize=(14, 8))
fig5.suptitle("ZADANIE DODATKOWE", fontsize=16)

#DEKETORA SOBELA
sobel_x = apply_convolution(gray_img, kernel_edge["Sobel X"])
sobel_y = apply_convolution(gray_img, kernel_edge["Sobel Y"])

sobel_magnitude = np.hypot(sobel_x, sobel_y)
sobel_magnitude = np.clip(sobel_magnitude, 0, 1)

plt.subplot(2, 3, 1)
plt.text(0.5, 0.5, "BONUS 1:\nMagnituda Sobela\nsqrt(Sx^2 + Sy^2)", ha='center', fontsize=12)
plt.axis('off')

plt.subplot(2, 3, 2)
plt.imshow(gray_img, cmap='gray')
plt.title("Oryginał")
plt.axis('off')

plt.subplot(2, 3, 3)
plt.imshow(sobel_magnitude, cmap='gray')
plt.title("Magnituda Sobela (X+Y)")
plt.axis('off')

#DODATKOWE FILTRY KRAWĘDZI (PREWITT I SCHARR)
prewitt_res = np.abs(apply_convolution(gray_img, kernel_bonus["Prewitt X"]))
scharr_res = np.abs(apply_convolution(gray_img, kernel_bonus["Scharr Y"]))

plt.subplot(2, 3, 4)
plt.text(0.5, 0.5, "BONUS 2:\nDodatkowe filtry\n(Prewitt i Scharr)", ha='center', fontsize=12)
plt.axis('off')

plt.subplot(2, 3, 5)
plt.imshow(prewitt_res, cmap='gray')
plt.title("Filtr Prewitta (Oś X)")
plt.axis('off')

plt.subplot(2, 3, 6)
plt.imshow(scharr_res, cmap='gray')
plt.title("Filtr Scharra (Oś Y)")
plt.axis('off')


plt.tight_layout()
plt.show()