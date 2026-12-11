# -*- coding: utf-8 -*-
"""
Created on Fri Jan 16 11:39:09 2026

"""

import numpy as np
import matplotlib.pyplot as plt


# Load the color image

img = plt.imread('boy.jpg')


#img shape: (height, width, 3)

#extract color channels
R = img[:, :, 0] # Red channel
G = img[:, :, 1] # Green channel 
B = img[:, :, 2] # Blue channel

#apply luminosity formula

gray_img = 0.299 * R + 0.587 * G + 0.114 * B




# ------------------------------------------------
# Posterization
# ------------------------------------------------

#convert to unsigned int8

img_uint8 = (img *255).astype(np.uint8) if img.dtype != np.uint8 else img

#posterize using integer division

posterized_img = (img_uint8 // 64) * 64

# -----------------------------------------------
# Display results
# -----------------------------------------------

plt.figure(figsize =(12,4))

#Original image

plt.subplot(1,3,1)
plt.imshow(img)
plt.title("Original Image")
plt.axis('off')

#Grayscale image

plt.subplot(1,3,2)
plt.imshow(gray_img, cmap='gray')
plt.title("Grayscale Image")
plt.axis('off')


#Posterized image
plt.subplot(1,3,3)
plt.imshow(posterized_img)
plt.title("Posterized Image (4 Levels)")
plt.axis('off')

plt.show()










