# -*- coding: utf-8 -*-
"""
Created on Fri Feb 13 09:56:37 2026

"""

import cv2
import numpy as np
import matplotlib.pyplot as plt

#read grayscale image
img = cv2.imread("lena.tif", 0)

#A

#negative transform
negative = 255 - img

plt.figure(figsize =(10,4))

plt.subplot(1,2,1)
plt.imshow(img, cmap='gray')
plt.title("Original")
plt.axis("off")

plt.subplot(1,2,2)
plt.imshow(negative, cmap='gray')
plt.title("Negative")
plt.axis("off")

plt.tight_layout()
plt.show()


