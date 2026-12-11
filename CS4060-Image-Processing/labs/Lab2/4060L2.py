# -*- coding: utf-8 -*-
"""
Created on Sat Jan 24 08:44:06 2026

"""

import numpy as np
import matplotlib.pyplot as plt
import cv2
import os


imagePath =  "panther.png"



imgPNG = cv2.imread(imagePath, -1)
imgRGB = cv2.cvtColor(imgPNG, cv2.COLOR_BGR2RGB)
plt.imshow(imgRGB)
print("image Dimension = {}".format(imgPNG.shape))



imgBGR = imgPNG[:,:,0:3]
imgMask = imgPNG[:,:,3]
plt.figure(figsize=[15,15])
plt.subplot(121);plt.imshow(imgBGR[:,:,::-1]);plt.title('Color channels');
plt.subplot(122);plt.imshow(imgMask,cmap='gray');plt.title('Alpha channel');