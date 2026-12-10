"""
Docstring for balls

Ping-pong Ball Detection

- Sets up color-based detection for orange ping-pong balls
- Draws a circle or box around detected balls
- Shows how many balls are detected on screen

@author: numafecher
"""
from picamera.array import PiRGBArray
from picamera import PiCamera
import cv2
import numpy as np
import gpiozero


img = #image from camera part

# Define the lower and upper bounds for the target color (in HSV colour space)
orange_lower = np.array([5, 50, 50],np.uint8)
orange_upper = np.array([15, 255, 255],np.uint8)

hsv_img = cv2.cvtColor(img,cv2.COLOR_BGR2HSV)

# Create a color mask to isolate the target color


# Find contours in the color mask 

# Initialize variables to track the largest object?

# Loop through detected contours
    # Figure out if each contour is a ball or not

