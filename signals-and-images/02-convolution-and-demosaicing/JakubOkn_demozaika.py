import numpy as np
import matplotlib.pyplot as plt
from scipy import ndimage
from skimage import io

image = io.imread('caterpillar.jpg')
image = image[:,:,:3]
h, w, _ = image.shape

def color_filter_array(mask, shape):
    tiled = np.dstack([
        np.tile(
            mask[:, :, channel],
            (int(np.ceil(shape[0] / mask.shape[0])),
             int(np.ceil(shape[1] / mask.shape[1])))
        )
        for channel in range(mask.shape[-1])
    ])
    return tiled[:shape[0], :shape[1], :]

bayer_mask = np.array([[[0, 1], [0, 0]],                   
                       [[1, 0], [0, 1]],                   
                       [[0, 0], [1, 0]]], dtype=np.uint8)  
bayer_mask = np.transpose(bayer_mask, axes=(1, 2, 0))

bayer_filter = color_filter_array(bayer_mask, shape=(h, w))

sensor_image = image * bayer_filter


demosaicking_convolution_mask = np.dstack([
    np.ones([2, 2]),        
    0.5 * np.ones([2, 2]),  
    np.ones([2, 2]),        
])

reconstructed_image = np.dstack([
    ndimage.convolve(sensor_image[:, :, channel], 
                     demosaicking_convolution_mask[:, :, channel], 
                     mode="constant", 
                     cval=0.0)
    for channel in range(3)
])


fig, axes = plt.subplots(1, 3, figsize=(18, 6))

axes[0].imshow(image)
axes[0].set_title('Oryginał')
axes[0].axis('off')

axes[1].imshow(sensor_image)
axes[1].set_title('Mozaika')
axes[1].axis('off')

axes[2].imshow(reconstructed_image)
axes[2].set_title('Zrekonstruowany')
axes[2].axis('off')

plt.tight_layout()
plt.show()