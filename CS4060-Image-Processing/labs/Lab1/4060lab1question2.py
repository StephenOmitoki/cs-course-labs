# -*- coding: utf-8 -*-
"""
Created on Fri Jan 16 10:52:44 2026

"""

# -*- coding: utf-8 -*-
"""
Created on Fri Jan 16 09:56:44 2026

"""

import numpy as np
import matplotlib.pyplot as plt

# x range

x = np.linspace(-5, 10, 20)

#functions

Y = 2*x**2 + 44*np.cos(x)
g = 3*x**2

#scatter plot of sampled points
plt.scatter(x,Y)

#interpolation
x_interp = np.linspace(-5,10,200)
y_interp = 2 *x_interp**2 + 44*np.cos(x_interp)

plt.plot(x_interp, y_interp)

plt.xlabel('x')
plt.ylabel('f(x)')



#show plot
plt.show() 