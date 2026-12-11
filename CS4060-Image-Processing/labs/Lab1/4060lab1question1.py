# -*- coding: utf-8 -*-
"""
Created on Fri Jan 16 09:56:44 2026

"""

import numpy as np
import matplotlib.pyplot as plt

# x range

x = np.linspace(-5, 10, 400)

#functions

f = 2*x**2 + 44*np.cos(x)
g = 3*x**2

#create figure and first axis
fig, ax1 = plt.subplots()

#plot f(x)
ax1.plot(x, f, color= 'red', linestyle= '--')
ax1.set_xlabel('x')
ax1.set_ylabel('f(x)')

#create second y-axis
ax2 = ax1.twinx()
ax2.plot(x,g)
ax2.set_ylabel('g(x)')

#show plot
plt.show() 