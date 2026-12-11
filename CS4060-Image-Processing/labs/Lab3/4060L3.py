# -*- coding: utf-8 -*-
"""
Created on Fri Jan 30 17:20:18 2026

"""
# --------------------------------------------------
# Step1: Read Image
# --------------------------------------------------

#matplotlib inline

#Import modules
import cv2
import matplotlib.pyplot as plt
#from datapath import DATA_PATH

import matplotlib
matplotlib.rcParams['figure.figsize'] = (10.0,10.0)

#Image Path

imgPath = "AmongUSQR.jpg"

#Read image

img = cv2.imread(imgPath)

# ------------------------------------------------
# Step2: Detect QR Code in the Image
# ------------------------------------------------

#Create a QRCodeDetector Object
#Variable name should be qrDecoder

qrDecoder = cv2.QRCodeDetector()



#Detect QR Code in the Image
#Output should be stored in
#opencvData, bbox, rectifiedImage
#in the same order

opencvData, bbox, rectifiedImage = qrDecoder.detectAndDecode(img)

#Check if a QR Code has been detected
if opencvData != None:
    print("QR Code Detected")
else:
    print("QR Code NOT Detected")    
    
# -----------------------------------------------------
# Step3: Draw bounding box around the detected QR Code   
# -----------------------------------------------------

if bbox is not None and len(bbox) > 0:
    
    # bbox shape: (1,4,2)
    
    points = bbox[0]
    n = len(points)

#Draw the bounding box
    for i in range (n):
        
       pt1 = (int(points[i][0]), int(points[i][1]))
       pt2 = (int(points[(i + 1) % n][0]), int(points[(i + 1) % n][1]))
        
       cv2.line(img, pt1, pt2,(255, 0, 0), 3)



# ------------------------------------------------
# Step 4: Print the Decoded Text
# ------------------------------------------------

#Since we have already detected and decoded the QR code
#using qrDecoder.detectAndDecode, we will directly 
#use the decoded text we obtained at that step (opencvdata)

print("QR Code Detected!")
print(opencvData)


# ------------------------------------------------
# Step 5: Save and display the result image
# ------------------------------------------------

#Write the result image
resultImagePath = "QRCode-Output.png"
cv2.imwrite(resultImagePath, img)

#Display result
imgRGB = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)
plt.imshow(imgRGB)
plt.axis("off")
plt.show()
    

