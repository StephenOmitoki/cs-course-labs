# CS4060 Image Processing: interactive app

A Streamlit app that runs my CS4060 Image Processing lab scripts on a sample image or on an image you upload. Each page shows the input and the result side by side, has sliders for the main parameters, and includes the original source file at the bottom.

Sample images come from scikit-image's built-in data set (`skimage.data`). Uploaded images are processed in memory and not stored.

## Pages

- **Grayscale and posterization**: `labs/Lab1/4060L1Q4.py` and `labs/Lab1/4060L1Q3.py` (colour channels, luminosity formula, posterize by integer division)
- **Alpha blending**: `labs/Lab2/4060L2.py` and `labs/Lab2/4060L2_1.py` (alpha channel, `align_background()`, alpha compositing)
- **QR code detection**: `labs/Lab3/4060L3.py` (`cv2.QRCodeDetector`, bounding box, decoded text)
- **Intensity transforms**: `labs/Lab4/4060L4Q1.py`, `labs/Lab4/4060L4Q1B.py`, `labs/Lab4/4060L4Q2B.py` (negative, `gamma_transform()`, log transform)
- **Bit-plane slicing**: `labs/Lab5/4060L5A.py`, `labs/Lab4/4060L4Q1D.py`, `labs/Lab5/L5Q5D.py` (8 bit planes, rebuild from the top planes, bit-plane histograms)
- **Histogram equalization**: `labs/Lab5/L5Q2.py` (histogram, CDF and look-up table written with loops)
- **Fourier spectrum**: `practice/fftlena.py` (2-D FFT, `fftshift`, log magnitude)
- **Box vs Gaussian filtering**: `practice/image_filtering_lab.py` (noise, box and Gaussian filters, zero/mirror/replicate padding)

Where a lab file defines functions (`align_background`, `gamma_transform`, and everything in `image_filtering_lab.py`), the app loads and calls those functions from the lab file itself. The other scripts read hard-coded image files and open plot windows, so the app repeats their processing steps with the same operations and parameters.

## Run locally

```
pip install -r requirements.txt
streamlit run app.py
```
