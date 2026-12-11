# -*- coding: utf-8 -*-
"""
Created on Fri Feb 27 13:39:03 2026

"""

import cv2
import numpy as np
import matplotlib.pyplot as plt

#load image in grayscale

#img = cv2.imread("lena.tif", 0) #0 = grayscale
img = cv2.imread("boy.jpg", 0)  #0 = grayscale

#extract 8 bit-planes

bit_planes = [] #initialize an empty array to store bit planes

for k in range(8):
    mask = 2**k            #power of 2 mask
    plane = (img & mask) >> k #shift bits right by k to extract k
    bit_planes.append(plane)
    
 #display bit-planes (2 x 4 grid)

plt.figure(figsize=(10,5))

for i in range(8):
    plt.subplot(2,4,i+1)
    plt.imshow(bit_planes[7-i]*255, cmap='gray')
    plt.title("Bit " + str(7-i))
    plt.axis("off")
    
plt.tight_layout()
plt.show()    
    