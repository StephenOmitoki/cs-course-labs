# -*- coding: utf-8 -*-
"""
Created on Wed Mar 11 11:05:36 2026

"""

import cv2
import numpy as np
import matplotlib.pyplot as plt

# -------------------------------------------
# 1. Load image in grayscale
# -------------------------------------------

img = cv2.imread("lena.tif",0) #readd image as grayscale

# -------------------------------------------
# find histogram
# -------------------------------------------

#hist[i] = number of pixels with intensity i

hist = np.zeros(256, dtype = int) #create array fo 256 zeros of type int

rows, cols = img.shape #get image dimensions e.g 512 x512

for r in range(rows):
    for c in range(cols):
        pixel_value = img[r,c] #read pixel intensity at position(r,c)
        hist[pixel_value] += 1 #increase count for that intensity. eg pixel_value [100] -> 1
        
# -------------------------------------------
# normalize histogram
# -------------------------------------------

#probability = count / total pixels

total_pixels = rows * cols #e.g 512 x 512
prob = hist / total_pixels #histogram count for ith pixel / total_pixels

# -------------------------------------------
# compute cumulative sum
# -------------------------------------------

cdf = np.zeros(256) #create another array to store cumulative probabilities

cdf[0] = prob[0] #first cdf == first prob, then we add down

for i in range (1, 256): #compute cdf from second value to the end
    cdf[i] = cdf[i-1] + prob[i] #current cdf = previous cdf + current probability

# -----------------------------------------
# look up table to map old intensity to new intensity
# -----------------------------------------

#s_k = round((L-1)* cdf[k]), l-1 = 255 fro 8-bit image

lut = np.zeros(256, dtype =np.uint8) #lut of 256 zeros of type unsigned int

for i in range(256): #compute mapping for every gray level
    lut[i] = round(255 * cdf[i]) #s_k

# ------------------------------------------
# apply look up table to get equalized image
# ------------------------------------------

equalized = np.zeros_like(img) #create array of zeros of size like original image

for r in range(rows):
    for c in range(cols):
        old_value = img [r, c] #read original intensity
        new_value = lut [old_value] # find mapped intenisty from LUT
        equalized[r, c] = new_value #store new value in equalized image
        
# -----------------------------------------
# histogram of equalized image
# -----------------------------------------

hist_eq = np.zeros(256, dtype=int) #create histogram fro equalized image

for r in range(rows):
    for c in range(cols):
        pixel_value = equalized[r,c] #read equalized pixel
        hist_eq[pixel_value] += 1 #increase count fro that pixel

# -----------------------------------------
# display results
# -----------------------------------------

plt.figure(figsize=(10,8))

#Original image

plt.subplot(2,2,1)
plt.imshow(img, cmap = 'gray')
plt.title("Original Image")
plt.axis("off")

#Original histogram
plt.subplot(2,2,2)
plt.plot(hist)
plt.title("Original Histogram")
plt.xlim([0,255])

#equalized image
plt.subplot(2,2,3)
plt.imshow(equalized, cmap='gray')
plt.title("Equalized Image")
plt.axis("off")

#equalized histogram
plt.subplot(2,2,4)
plt.plot(hist_eq)
plt.title("Equalized Histogram")
plt.xlim([0,255])

plt.tight_layout()
plt.show()
        
        

