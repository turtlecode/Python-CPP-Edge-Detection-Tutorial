
import ctypes
import numpy as np
from PIL import Image

# Load the C++ shared library
lib = ctypes.cdll.LoadLibrary("./edge_detector.so")

# Define the function argument types
lib.edge_detect.argtypes = [
    ctypes.POINTER(ctypes.c_uint8),
    ctypes.POINTER(ctypes.c_uint8),
    ctypes.c_int,
    ctypes.c_int
]

# Load the input image (convert to grayscale)
img = Image.open("car.png").convert("L")
arr = np.array(img, dtype=np.uint8)
output = np.zeros_like(arr)

# Call the C++ edge detection function
lib.edge_detect(
    arr.ctypes.data_as(ctypes.POINTER(ctypes.c_uint8)),
    output.ctypes.data_as(ctypes.POINTER(ctypes.c_uint8)),
    arr.shape[1],
    arr.shape[0]
)

# Save and display the result
Image.fromarray(output).save("edges.jpg")
print("Edge detection complete! Saved as 'edges.jpg'.")
