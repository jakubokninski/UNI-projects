from skimage import io
import matplotlib.pyplot as plt


image = io.imread("yomenik.jpg")
plt.imshow(image)
plt.axis('off')
plt.show()

