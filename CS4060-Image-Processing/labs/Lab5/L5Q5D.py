# -*- coding: utf-8 -*-
"""
Created on Fri Feb 27 14:13:41 2026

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

#plt.figure(figsize=(10,5))

#for i in range(8):
 #   plt.subplot(2,4,i+1)
 #   plt.imshow(bit_planes[7-i]*255, cmap='gray')
 #   plt.title("Bit " + str(7-i))
  #  plt.axis("off")
    
#plt.tight_layout()
#plt.show()    
    
#reconstruct compressed image with bits 7,6,5

compressed = (bit_planes[7]*128 + bit_planes[6]*64 + bit_planes[5]*32)
compressed = compressed.astype(np.uint8)

#original
#plt.figure(figsize=(8,4))

#plt.subplot(1,2,1)
#plt.imshow(img, cmap='gray')
#plt.title("Original")
#plt.axis("off")

#compressed
#plt.subplot(1,2,2)
#plt.imshow(compressed, cmap='gray')
#plt.title("Compressed (7,6,5)")
#plt.axis("off")

##plt.tight_layout()
#plt.show()

#Histogram
plt.figure(figsize=(10,5))

for i in range(8):
    plt.subplot(2,4,i+1)
    plt.hist(bit_planes[i].flatten(), bins = 2)
    plt.xticks([0,1])
    plt.title("Hist Bit " + str(i))
    
plt.tight_layout()
plt.show()    
