"""
CS4060 Image Processing - lab work as an interactive Streamlit app.

Each page runs one or more of the lab scripts from labs/ and practice/
on a sample image (or an image you upload) and shows the result next to
the input. The original source file is shown at the bottom of each page.

Run locally:  streamlit run app.py
"""

import matplotlib
matplotlib.use("Agg")  # draw plots off-screen; no desktop windows

import cv2
import matplotlib.pyplot as plt
import numpy as np
import streamlit as st

import ip_helpers as hp

st.set_page_config(page_title="CS4060 Image Processing Labs", layout="wide")


# =============================================================================
# SHARED PIECES
# =============================================================================

def show_source(path, label=None):
    """Show the original lab file in a collapsible box."""
    name = label or path.relative_to(hp.COURSE_DIR).as_posix()
    with st.expander("Source: " + name):
        st.code(hp.read_source(path), language="python")


def show_images(items):
    """Show (image, caption) pairs side by side."""
    cols = st.columns(len(items))
    for col, (img, caption) in zip(cols, items):
        with col:
            st.image(hp.show_ready(img), caption=caption)


def show_figure(fig):
    st.pyplot(fig)
    plt.close(fig)


@st.cache_data(show_spinner=False)
def get_sample(name):
    return hp.load_sample(name)


@st.cache_data(show_spinner=False)
def get_upload(file_bytes, keep_alpha=False):
    return hp.decode_upload(file_bytes, keep_alpha)


@st.cache_resource(show_spinner=False)
def get_filtering_module():
    """practice/image_filtering_lab.py keeps its work in functions, so import it."""
    return hp.import_script(hp.practice_file("image_filtering_lab.py"), "image_filtering_lab")


def pick_input_image():
    """Sidebar control shared by every page: a sample image or an upload."""
    st.sidebar.subheader("Input image")
    choice = st.sidebar.selectbox("Sample image", list(hp.SAMPLE_IMAGES.keys()), key="sample")
    upload = st.sidebar.file_uploader("Or upload your own (PNG/JPG)",
                                      type=["png", "jpg", "jpeg", "bmp", "tif", "tiff"],
                                      key="upload")
    if upload is not None:
        img = get_upload(upload.getvalue())
        if img is not None:
            return img, upload.name
        st.sidebar.warning("That file could not be read as an image. Using the sample instead.")
    return get_sample(choice), choice


# =============================================================================
# 1. GRAYSCALE AND POSTERIZATION  (Lab1/4060L1Q3.py, Lab1/4060L1Q4.py)
# =============================================================================

def page_grayscale(img, img_name):
    st.header("Grayscale conversion and posterization")
    st.write("Splits the colour image into R, G and B channels, combines them with the "
             "luminosity formula **0.299 R + 0.587 G + 0.114 B**, then posterizes the colour "
             "image with integer division: **(img // step) * step**.")

    rgb = hp.to_rgb(img)
    levels = st.select_slider("Posterize levels per channel (the lab uses 4, a step of 64)",
                              options=[2, 4, 8, 16, 32], value=4, key="poster_levels")
    step = 256 // levels

    # Same steps as 4060L1Q4.py
    R = rgb[:, :, 0]
    G = rgb[:, :, 1]
    B = rgb[:, :, 2]
    gray_img = 0.299 * R + 0.587 * G + 0.114 * B
    img_uint8 = rgb if rgb.dtype == np.uint8 else (rgb * 255).astype(np.uint8)
    posterized_img = (img_uint8 // step) * step

    show_images([(rgb, "Original: " + img_name),
                 (gray_img, "Grayscale (luminosity formula)"),
                 (posterized_img, "Posterized ({} levels, step {})".format(levels, step))])

    with st.expander("Individual colour channels (4060L1Q3.py shows the green channel)"):
        show_images([(R, "Red channel"), (G, "Green channel"), (B, "Blue channel")])

    show_source(hp.lab_file("Lab1", "4060L1Q4.py"))
    show_source(hp.lab_file("Lab1", "4060L1Q3.py"))


# =============================================================================
# 2. ALPHA COMPOSITING  (Lab2/4060L2.py, Lab2/4060L2_1.py)
# =============================================================================

def page_compositing():
    st.header("Alpha channel and alpha blending")
    st.write("Reads a PNG with an alpha (transparency) channel, separates the colour "
             "channels from the alpha mask, resizes the background to match the foreground "
             "with `align_background()`, then blends: "
             "**composite = alpha * foreground + (1 - alpha) * background**.")

    # align_background() is loaded straight from the lab file
    funcs = hp.load_functions_from_script(hp.lab_file("Lab2", "4060L2_1.py"), ["align_background"])
    align_background = funcs["align_background"]

    col_a, col_b = st.columns(2)
    with col_a:
        fg_choice = st.radio("Foreground (needs transparency)",
                             ["Astronaut with a soft round mask", "Star badge made in code (PNG with alpha)",
                              "Upload a PNG with transparency"], key="fg_choice")
        radius = st.slider("Mask size (sample foreground)", 0.3, 1.0, 0.7, 0.05, key="mask_radius")
        feather = st.slider("Mask edge softness (sample foreground)", 0.0, 0.6, 0.2, 0.05,
                            key="mask_feather")
        fg_upload = None
        if fg_choice.startswith("Upload"):
            fg_upload = st.file_uploader("Foreground PNG", type=["png"], key="fg_upload")
    with col_b:
        bg_choice = st.selectbox("Background", ["Coffee (colour)", "Rocket (colour)",
                                                "Cat (colour)", "Astronaut (colour)"], key="bg_choice")
        bg_upload = st.file_uploader("Or upload a background", type=["png", "jpg", "jpeg"],
                                     key="bg_upload")

    # Build the RGBA foreground (the lab reads panther.png with cv2.imread(path, -1))
    fg = None
    if fg_choice.startswith("Star"):
        fg = get_sample_badge()
    elif fg_upload is not None:
        fg = get_upload(fg_upload.getvalue(), keep_alpha=True)
        if fg is None or fg.ndim != 3 or fg.shape[2] != 4:
            st.warning("That image has no alpha channel, so the sample foreground is used instead.")
            fg = None
    if fg is None:
        astro = get_sample("Astronaut (colour)")
        alpha_mask = hp.soft_round_alpha(astro.shape[0], astro.shape[1], radius, feather)
        fg = np.dstack([astro, alpha_mask])

    bg = None
    if bg_upload is not None:
        bg = get_upload(bg_upload.getvalue())
    if bg is None:
        bg = get_sample(bg_choice)
    bg = hp.to_rgb(bg)

    # Same steps as 4060L2_1.py (images are already RGB here)
    fg_color = fg[:, :, 0:3]
    alpha = fg[:, :, 3]
    bg_aligned = align_background(bg, fg_color.shape)
    alpha_f = alpha.astype(float) / 255.0
    alpha_f = alpha_f[:, :, np.newaxis]
    composite = alpha_f * fg_color + (1 - alpha_f) * bg_aligned
    composite = composite.astype(np.uint8)

    st.subheader("Channels (4060L2.py)")
    show_images([(fg_color, "Colour channels"), (alpha, "Alpha channel")])
    st.subheader("Blending (4060L2_1.py)")
    show_images([(fg_color, "Foreground"), (bg_aligned, "Aligned background"),
                 (composite, "Alpha blended result")])

    show_source(hp.lab_file("Lab2", "4060L2_1.py"))
    show_source(hp.lab_file("Lab2", "4060L2.py"))


@st.cache_data(show_spinner=False)
def get_sample_badge():
    return hp.limit_size(hp.make_badge_rgba())


# =============================================================================
# 3. QR CODE DETECTION  (Lab3/4060L3.py)
# =============================================================================

def page_qr():
    st.header("QR code detection and decoding")
    st.write("Uses OpenCV's `QRCodeDetector.detectAndDecode()` to find a QR code in a photo, "
             "draws its bounding box with `cv2.line()` and prints the decoded text.")

    source = st.radio("Test image", ["Generate a QR code on a photo", "Upload a photo with a QR code"],
                      key="qr_source", horizontal=True)
    scene = None
    if source.startswith("Generate"):
        col_a, col_b = st.columns(2)
        with col_a:
            text = st.text_input("Text to encode", "CS4060 Image Processing - Lab 3", key="qr_text")
        with col_b:
            angle = st.slider("Rotate the photo (degrees)", -45, 45, 15, key="qr_angle")
        if text.strip():
            scene = make_scene(text, angle)
        if scene is None:
            st.warning("Enter some text to encode.")
    else:
        upload = st.file_uploader("Photo with a QR code", type=["png", "jpg", "jpeg"], key="qr_upload")
        if upload is not None:
            scene = get_upload(upload.getvalue())
            if scene is not None:
                scene = hp.to_rgb(scene)

    if scene is None:
        show_source(hp.lab_file("Lab3", "4060L3.py"))
        return

    # Same steps as 4060L3.py (the lab works on a BGR image from cv2.imread)
    img = cv2.cvtColor(scene, cv2.COLOR_RGB2BGR)
    original = img.copy()
    qrDecoder = cv2.QRCodeDetector()
    opencvData, bbox, rectifiedImage = qrDecoder.detectAndDecode(img)

    if bbox is not None and len(bbox) > 0:
        points = bbox[0]
        n = len(points)
        for i in range(n):
            pt1 = (int(points[i][0]), int(points[i][1]))
            pt2 = (int(points[(i + 1) % n][0]), int(points[(i + 1) % n][1]))
            cv2.line(img, pt1, pt2, (255, 0, 0), 3)

    show_images([(cv2.cvtColor(original, cv2.COLOR_BGR2RGB), "Input"),
                 (cv2.cvtColor(img, cv2.COLOR_BGR2RGB), "Result with bounding box")])
    if opencvData:
        st.success("QR code detected. Decoded text: " + opencvData)
    elif bbox is not None:
        st.warning("A QR code was found but could not be decoded.")
    else:
        st.error("No QR code detected.")
    if rectifiedImage is not None and getattr(rectifiedImage, "size", 0) > 0:
        with st.expander("Rectified QR code returned by the detector"):
            st.image(hp.show_ready(rectifiedImage), caption="Straightened code")

    show_source(hp.lab_file("Lab3", "4060L3.py"))


@st.cache_data(show_spinner=False)
def make_scene(text, angle):
    return hp.make_qr_scene(text, get_sample("Coffee (colour)"), angle)


# =============================================================================
# 4. INTENSITY TRANSFORMS  (Lab4: negative, gamma, log)
# =============================================================================

def page_intensity(img, img_name):
    st.header("Point (intensity) transforms")
    st.write("Three transforms that change each pixel on its own: the **negative** "
             "(255 - f), **gamma** correction ((f/255)^gamma * 255) and the **log** transform "
             "(log(1 + f), scaled back to 0-255).")

    gray = hp.to_gray(img)
    funcs = hp.load_functions_from_script(hp.lab_file("Lab4", "4060L4Q1B.py"), ["gamma_transform"])
    gamma_transform = funcs["gamma_transform"]

    gamma = st.slider("Gamma (below 1 brightens, above 1 darkens)", 0.1, 3.0, 0.4, 0.1, key="gamma")

    # 4060L4Q1.py
    negative = 255 - gray
    # 4060L4Q1B.py
    gamma_img = gamma_transform(gray, gamma)
    # 4060L4Q2B.py
    img_float = gray.astype(np.float32)
    log_img = np.log(1 + img_float)
    log_img = log_img / log_img.max() * 255
    log_img = np.uint8(log_img)

    show_images([(gray, "Original (grayscale): " + img_name), (negative, "Negative"),
                 (gamma_img, "Gamma = {:.1f}".format(gamma)), (log_img, "log(1 + f)")])

    with st.expander("The lab's gamma sweep: 0.2, 0.4, 0.6, 0.8, 1.2, 1.5, 2.0, 3.0"):
        gammas = [0.2, 0.4, 0.6, 0.8, 1.2, 1.5, 2.0, 3.0]
        fig = plt.figure(figsize=(9, 9))
        plt.subplot(3, 3, 1)
        plt.imshow(gray, cmap="gray")
        plt.title("Original")
        plt.axis("off")
        pos = 2
        for g in gammas:
            plt.subplot(3, 3, pos)
            plt.imshow(gamma_transform(gray, g), cmap="gray", vmin=0, vmax=255)
            plt.title("gamma = " + str(g))
            plt.axis("off")
            pos += 1
        plt.tight_layout()
        show_figure(fig)

    show_source(hp.lab_file("Lab4", "4060L4Q1.py"))
    show_source(hp.lab_file("Lab4", "4060L4Q1B.py"))
    show_source(hp.lab_file("Lab4", "4060L4Q2B.py"))


# =============================================================================
# 5. BIT-PLANE SLICING  (Lab5/4060L5A.py, Lab4/4060L4Q1D.py, Lab5/L5Q5D.py)
# =============================================================================

def page_bitplanes(img, img_name):
    st.header("Bit-plane slicing and compression")
    st.write("An 8-bit pixel is the sum of 8 bits. Each **bit plane** is extracted with a mask "
             "and a shift: **(img & 2^k) >> k**. Keeping only the top planes (the lab keeps "
             "bits 7, 6 and 5) gives a compressed image that still looks close to the original.")

    gray = hp.to_gray(img)

    # Same steps as 4060L5A.py
    bit_planes = []
    for k in range(8):
        mask = 2 ** k
        plane = (gray & mask) >> k
        bit_planes.append(plane)

    st.subheader("The 8 bit planes (4060L5A.py)")
    row1 = st.columns(4)
    row2 = st.columns(4)
    for i, col in enumerate(row1 + row2):
        bit = 7 - i
        with col:
            st.image((bit_planes[bit] * 255).astype(np.uint8), caption="Bit " + str(bit))

    st.subheader("Rebuild from selected planes (4060L4Q1D.py)")
    keep = st.multiselect("Bit planes to keep (the lab keeps 7, 6 and 5)",
                          options=[7, 6, 5, 4, 3, 2, 1, 0], default=[7, 6, 5], key="keep_bits")
    compressed = np.zeros(gray.shape, dtype=np.int32)
    for k in keep:
        compressed = compressed + bit_planes[k].astype(np.int32) * (2 ** k)
    compressed = compressed.astype(np.uint8)
    label = ",".join(str(k) for k in sorted(keep, reverse=True)) or "none"
    show_images([(gray, "Original: " + img_name), (compressed, "Rebuilt from bits " + label)])

    with st.expander("Histogram of each bit plane (L5Q5D.py)"):
        fig = plt.figure(figsize=(10, 5))
        for i in range(8):
            plt.subplot(2, 4, i + 1)
            plt.hist(bit_planes[i].flatten(), bins=2)
            plt.xticks([0, 1])
            plt.title("Hist Bit " + str(i))
        plt.tight_layout()
        show_figure(fig)

    show_source(hp.lab_file("Lab5", "4060L5A.py"))
    show_source(hp.lab_file("Lab4", "4060L4Q1D.py"))
    show_source(hp.lab_file("Lab5", "L5Q5D.py"))


# =============================================================================
# 6. HISTOGRAM EQUALIZATION  (Lab5/L5Q2.py)
# =============================================================================

@st.cache_data(show_spinner=False)
def equalize_like_lab(img):
    """
    Histogram equalization written out step by step, exactly as in L5Q2.py:
    count pixels, normalize, cumulative sum, look-up table, apply, re-count.
    """
    hist = np.zeros(256, dtype=int)
    rows, cols = img.shape
    for r in range(rows):
        for c in range(cols):
            pixel_value = img[r, c]
            hist[pixel_value] += 1

    total_pixels = rows * cols
    prob = hist / total_pixels

    cdf = np.zeros(256)
    cdf[0] = prob[0]
    for i in range(1, 256):
        cdf[i] = cdf[i - 1] + prob[i]

    lut = np.zeros(256, dtype=np.uint8)
    for i in range(256):
        lut[i] = round(255 * cdf[i])

    equalized = np.zeros_like(img)
    for r in range(rows):
        for c in range(cols):
            old_value = img[r, c]
            new_value = lut[old_value]
            equalized[r, c] = new_value

    hist_eq = np.zeros(256, dtype=int)
    for r in range(rows):
        for c in range(cols):
            pixel_value = equalized[r, c]
            hist_eq[pixel_value] += 1

    return hist, equalized, hist_eq, lut


def page_histogram(img, img_name):
    st.header("Histogram equalization from scratch")
    st.write("Builds the histogram with nested loops, turns it into probabilities, takes the "
             "cumulative sum (CDF) and maps every gray level k to **round(255 * CDF[k])** "
             "through a look-up table. No `cv2.equalizeHist()` shortcut.")

    gray = hp.to_gray(img)
    squeeze = st.slider("Reduce the input's contrast first (0 = use the image as is)",
                        0, 80, 0, 5, key="squeeze",
                        help="Squeezes the gray levels into a narrower range so the effect "
                             "of equalization is easier to see. The Low contrast sample is already "
                             "low contrast.")
    if squeeze > 0:
        scale = (100 - squeeze) / 100.0
        gray = (gray.astype(np.float64) * scale + 128 * (1 - scale)).astype(np.uint8)

    with st.spinner("Running the pixel loops..."):
        hist, equalized, hist_eq, lut = equalize_like_lab(gray)

    fig = plt.figure(figsize=(10, 8))
    plt.subplot(2, 2, 1)
    plt.imshow(gray, cmap="gray", vmin=0, vmax=255)
    plt.title("Original Image")
    plt.axis("off")
    plt.subplot(2, 2, 2)
    plt.plot(hist)
    plt.title("Original Histogram")
    plt.xlim([0, 255])
    plt.subplot(2, 2, 3)
    plt.imshow(equalized, cmap="gray", vmin=0, vmax=255)
    plt.title("Equalized Image")
    plt.axis("off")
    plt.subplot(2, 2, 4)
    plt.plot(hist_eq)
    plt.title("Equalized Histogram")
    plt.xlim([0, 255])
    plt.tight_layout()
    show_figure(fig)

    # Check the hand-written version against OpenCV's built-in function
    opencv_eq = cv2.equalizeHist(gray)
    diff = int(np.abs(opencv_eq.astype(int) - equalized.astype(int)).max())
    st.caption("Check against cv2.equalizeHist(): largest difference is {} gray level(s). "
               "(OpenCV rescales the CDF from its first non-zero value, so small "
               "differences are expected.)".format(diff))

    with st.expander("Look-up table: old gray level -> new gray level"):
        fig2 = plt.figure(figsize=(6, 4))
        plt.plot(np.arange(256), lut)
        plt.xlabel("Input gray level")
        plt.ylabel("Output gray level")
        plt.xlim([0, 255])
        plt.ylim([0, 255])
        plt.tight_layout()
        show_figure(fig2)

    show_source(hp.lab_file("Lab5", "L5Q2.py"))


# =============================================================================
# 7. FOURIER TRANSFORM  (practice/fftlena.py)
# =============================================================================

def page_fourier(img, img_name):
    st.header("2-D Fourier transform: magnitude spectrum")
    st.write("Takes the 2-D FFT of the image, shifts the zero frequency to the centre with "
             "`fftshift`, and shows **log(1 + |F|)** so the wide range of magnitudes is visible. "
             "Bright lines in the spectrum come from strong straight edges in the image.")

    gray = hp.to_gray(img)

    # Same steps as fftlena.py
    F = np.fft.fft2(gray)
    F_shifted = np.fft.fftshift(F)
    magnitude = np.abs(F_shifted)
    log_spectrum = np.log(1 + magnitude)

    # Scale to 0-255 for display, the same normalization used in 4060L4Q2B.py
    spectrum_view = np.uint8(log_spectrum / log_spectrum.max() * 255)

    show_images([(gray, "Image (grayscale): " + img_name), (spectrum_view, "FFT Magnitude Spectrum")])
    show_source(hp.practice_file("fftlena.py"))


# =============================================================================
# 8. BOX VS GAUSSIAN FILTERING  (practice/image_filtering_lab.py)
# =============================================================================

def page_filtering(img, img_name):
    st.header("Noise removal: box filter vs Gaussian filter")
    st.write("Adds Gaussian noise, then smooths it with a **box (mean) filter** and a "
             "**Gaussian filter** of the same size, using zero, mirror or replicate padding at "
             "the borders. All filtering here calls the functions in `image_filtering_lab.py`.")

    lab = get_filtering_module()

    col_a, col_b = st.columns(2)
    with col_a:
        source = st.radio("Image", ["Synthetic test image from the lab", "Input image from the sidebar"],
                          key="filter_source")
        noise_std = st.slider("Noise standard deviation (lab: 25)", 5, 60, 25, 5, key="noise_std")
        ksize = st.select_slider("Kernel size (lab: 5 x 5)", options=[3, 5, 7, 9, 11, 15],
                                 value=5, key="ksize")
    with col_b:
        sigma = st.slider("Gaussian sigma (lab tries 1, 3 and 10)", 0.5, 10.0, 1.0, 0.5, key="sigma")
        pad_name = st.radio("Border padding", list(lab.BORDER_MODES.keys()), key="pad_mode")

    if source.startswith("Synthetic"):
        original = lab.create_test_image(256)
        name = "synthetic test image"
    else:
        original = hp.to_gray(img)
        name = img_name
    pad_cv2 = lab.BORDER_MODES[pad_name]

    noisy, noise_matrix = lab.add_gaussian_noise(original, std=noise_std)
    box_result = lab.apply_box_filter_with_padding(noisy, pad_cv2, ksize=ksize)
    gaus_result = lab.apply_gaussian_filter_with_padding(noisy, sigma, pad_cv2, ksize=ksize)

    show_images([(original, "Original: " + name),
                 (noisy, "Noisy (std {})".format(noise_std)),
                 (box_result, "Box {0}x{0}".format(ksize)),
                 (gaus_result, "Gaussian {0}x{0}, sigma {1}".format(ksize, sigma))])

    # How close each result is to the clean image (higher is better)
    m1, m2, m3 = st.columns(3)
    m1.metric("PSNR noisy vs original", "{:.1f} dB".format(cv2.PSNR(original, noisy)))
    m2.metric("PSNR box vs original", "{:.1f} dB".format(cv2.PSNR(original, box_result)))
    m3.metric("PSNR Gaussian vs original", "{:.1f} dB".format(cv2.PSNR(original, gaus_result)))

    with st.expander("Padding comparison at these settings"):
        for row_label, use_box in [("Box", True), ("Gaussian", False)]:
            items = []
            for pname, pmode in lab.BORDER_MODES.items():
                if use_box:
                    out = lab.apply_box_filter_with_padding(noisy, pmode, ksize=ksize)
                else:
                    out = lab.apply_gaussian_filter_with_padding(noisy, sigma, pmode, ksize=ksize)
                items.append((out, row_label + " - " + pname))
            show_images(items)

    with st.expander("Kernels and noise matrix"):
        box_k = lab.make_box_filter(ksize)
        gauss_1d = cv2.getGaussianKernel(ksize, sigma)
        gauss_k = gauss_1d @ gauss_1d.T
        k1, k2 = st.columns(2)
        with k1:
            st.write("Box kernel ({0}x{0}, each cell = 1/{1})".format(ksize, ksize * ksize))
            st.dataframe(np.round(box_k, 4))
        with k2:
            st.write("Gaussian kernel ({0}x{0}, sigma {1}), sum = {2:.4f}".format(
                ksize, sigma, gauss_k.sum()))
            st.dataframe(np.round(gauss_k, 4))
        noise_vis = np.clip(noise_matrix + 128, 0, 255).astype(np.uint8)
        st.image(noise_vis, caption="Noise matrix (shifted +128 for visibility)")

    show_source(hp.practice_file("image_filtering_lab.py"))


# =============================================================================
# HOME PAGE
# =============================================================================

def page_home(img, img_name):
    st.header("CS4060 Image Processing labs")
    st.write("This app runs my Python lab work from the CS4060 Image Processing course "
             "with OpenCV and NumPy. Pick a lab in the sidebar. "
             "Every page works on the sample image chosen in the sidebar, or on an image you "
             "upload, and shows the original source file at the bottom.")
    st.markdown(
        "- **Grayscale and posterization** - colour channels, luminosity formula, integer-division posterize (Lab 1)\n"
        "- **Alpha blending** - alpha channel, background alignment, compositing (Lab 2)\n"
        "- **QR code detection** - detect, outline and decode a QR code (Lab 3)\n"
        "- **Intensity transforms** - negative, gamma, log (Lab 4)\n"
        "- **Bit-plane slicing** - 8 bit planes, compression with the top planes (Labs 4 and 5)\n"
        "- **Histogram equalization** - written from scratch with loops and a look-up table (Lab 5)\n"
        "- **Fourier spectrum** - 2-D FFT magnitude spectrum (practice)\n"
        "- **Box vs Gaussian filtering** - noise removal with three padding modes (practice)"
    )
    st.image(hp.show_ready(img), caption="Current input image: " + img_name)
    st.caption("Sample images are public domain or CC0 photos from scikit-image's data set, "
               "plus a low-contrast image and a star badge made in code. "
               "Uploaded images are processed in memory and not stored.")


# =============================================================================
# MAIN
# =============================================================================

PAGES = {
    "Home": page_home,
    "1. Grayscale and posterization": page_grayscale,
    "2. Alpha blending": page_compositing,
    "3. QR code detection": page_qr,
    "4. Intensity transforms": page_intensity,
    "5. Bit-plane slicing": page_bitplanes,
    "6. Histogram equalization": page_histogram,
    "7. Fourier spectrum": page_fourier,
    "8. Box vs Gaussian filtering": page_filtering,
}

# These pages pick their own images, so they skip the shared sidebar input
OWN_INPUT_PAGES = ["2. Alpha blending", "3. QR code detection"]


def main():
    st.sidebar.title("CS4060 Image Processing")
    page = st.sidebar.radio("Lab", list(PAGES.keys()), key="page")

    if page in OWN_INPUT_PAGES:
        st.sidebar.caption("This page has its own image controls.")
        PAGES[page]()
    else:
        img, img_name = pick_input_image()
        PAGES[page](img, img_name)


main()
