# -*- coding: utf-8 -*-
"""
Created on Fri Feb 13 13:35:17 2026

"""

import cv2
import numpy as np
import matplotlib.pyplot as plt

# ----------------------------------------------
# Load image
# ----------------------------------------------

img = cv2.imread("lena.tif", 0)

# ---------------------------------------------
# Convert to float for log math
# ---------------------------------------------

img_float = img.astype(np.float32)

# ---------------------------------------------
# Log transform
# s = log(1 + f)
# ---------------------------------------------

log_img = np.log(1 + img_float)

# ---------------------------------------------
# Normalize to [0,255] for display
# ---------------------------------------------

log_img = log_img / log_img.max() * 255
log_img = np.uint8(log_img)

# --------------------------------------------
# Display with matplotlib
# --------------------------------------------

plt.figure(figsize=(10,5))

plt.subplot(1,2,1)
plt.imshow(img, cmp ='gray')
plt.title("Original Spectrum")
plt.axis("off")

plt.subplot(1,2,2)
plt.imshow(log_img, cmap ='gray')
plt.title("log(1+f)")
plt.axis("off")

plt.tight_layout()
plt.show()