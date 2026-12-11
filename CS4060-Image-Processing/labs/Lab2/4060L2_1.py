# -*- coding: utf-8 -*-
"""
Created on Sat Jan 24 08:44:06 2026

"""

import numpy as np
import matplotlib.pyplot as plt
import cv2

# -------------------------------------
# resize function
# -------------------------------------

def align_background(bg, fg_shape):
    h,w = fg_shape[:2] #h = fg_shape[0], w = fg_shape[1]
  
    bg_resized = cv2.resize(bg, (w,h))
    return bg_resized

# -------------------------------------
# load images
# -------------------------------------

fg_path = "panther.png"
bg_path = "savana.jpg"

fg = cv2.imread(fg_path, -1) #Red,Green, Blue and Alpha Channel
bg = cv2.imread(bg_path)


# ------------------------------------
# Separate channels
# ------------------------------------

fg_color = fg[:,:, 0:3]
alpha = fg[:,:,3]

fg_color = cv2.cvtColor(fg_color, cv2.COLOR_BGR2RGB)
bg = cv2.cvtColor(bg, cv2.COLOR_BGR2RGB)

#align background with foreground

bg = align_background(bg, fg_color.shape)

#normalize alpha

alpha = alpha.astype(float) / 255.0
alpha = alpha[:,:, np.newaxis]

# ----------------------------------
# alpha blending formula
# ----------------------------------

composite = alpha * fg_color + (1 - alpha) * bg
composite = composite.astype(np.uint8)

# ---------------------------------
# Display Results
# ---------------------------------

plt.figure(figsize=(18,6))

plt.subplot(131)
plt.imshow(fg_color)
plt.title("Foreground")
plt.axis("off")


plt.subplot(132)
plt.imshow(bg)
plt.title("Aligned Background")
plt.axis("off")

plt.subplot(133)
plt.imshow(composite)
plt.title("Alpha Blended Result")
plt.axis("off")

plt.tight_layout()
plt.show



    