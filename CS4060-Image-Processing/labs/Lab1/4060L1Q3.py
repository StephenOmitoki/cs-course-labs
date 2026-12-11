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
plt.imshow(G)

gray_img = 0.299 * R + 0.587 * G + 0.114 * B

#display grayscale image

#plt.imshow(gray_img, cmap='gray')
plt.axis('off')
plt.show()