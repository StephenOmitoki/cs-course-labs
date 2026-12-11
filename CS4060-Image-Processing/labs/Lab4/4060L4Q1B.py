# -*- coding: utf-8 -*-
"""
Created on Fri Feb 13 10:13:19 2026

"""

import cv2
import numpy as np
import matplotlib.pyplot as plt

#-------------------------------------
# Load image
#-------------------------------------

img = cv2.imread("lena.tif", 0)

# -------------------------------------
# Gamma function
# -------------------------------------

def gamma_transform(img, gamma):
    norm = img / 255.0
    result = norm**gamma
    return np.uint8(result * 255)

#gammas 
gammas = [0.2, 0.4, 0.6, 0.8, #brighten
          1.2, 1.5, 2.0, 3.0] #darken

# -------------------------------------
# Plot
# -------------------------------------

plt.figure(figsize=(12,12))

plt.subplot(3,3,1) #position 1 used for original
plt.imshow(img, cmap ='gray')
plt.title("Original")
plt.axis("off")

pos = 2 #start placing gammas from position 2

for g in gammas:
    out = gamma_transform(img, g)
    
    plt.subplot(3,3, pos)
    plt.imshow(out, cmap='gray')
    plt.title("gamma")
    plt.axis("off")
    
    pos += 1 #move to the next subplot
    
plt.tight_layout()
plt.show()    