# -*- coding: utf-8 -*-
"""
Created on Sun Feb 15 11:30:00 2026

"""

import numpy as np
import cv2
import matplotlib.pyplot as plt

img = cv2.imread("lena.tif", 0) #grayscale

F = np.fft.fft2(img)
F_shifted = np.fft.fftshift(F)

magnitude = np.abs(F_shifted)
log_spectrum = np.log(1 + magnitude)

plt.imshow(log_spectrum, cmap ='gray')
plt.title("FFT Magnitude Spectrum")
plt.show()