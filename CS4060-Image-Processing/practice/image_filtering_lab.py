"""
Image Processing Lab - Problem 1
Topics: Grayscale conversion, Noise addition, Box/Gaussian filtering,
        Zero/Mirror/Replicate padding with varying sigma values.
Course: Image Processing & Computer Vision
"""

import cv2
import numpy as np
import matplotlib.pyplot as plt
import matplotlib.gridspec as gridspec

# =============================================================================
# STEP 1 – Create a synthetic test image (camera-man style gradient + shapes)
#           Using a synthetic image so the script runs without any external file.
#           Replace with: img_color = cv2.imread("your_image.jpg") if you have one.
# =============================================================================

def create_test_image(size=256):
    """
    Build a simple synthetic grayscale test image with:
    - A smooth gradient background
    - A bright rectangle and a dark circle
    This gives us clear edges to see filter effects.
    """
    img = np.zeros((size, size), dtype=np.float64)

    # Gradient background (0 → 180 left-to-right)
    for col in range(size):
        img[:, col] = col * (180 / size)

    # Bright rectangle (intensity 220)
    img[60:120, 60:120] = 220

    # Dark circle (intensity 30)
    cx, cy, r = size // 2 + 50, size // 2 + 50, 35
    Y, X = np.ogrid[:size, :size]
    mask = (X - cx) ** 2 + (Y - cy) ** 2 <= r ** 2
    img[mask] = 30

    return img.astype(np.uint8)


# =============================================================================
# STEP 2 – Add Gaussian noise using a separate numpy noise matrix
# =============================================================================

def add_gaussian_noise(gray_img, mean=0, std=25, seed=42):
    """
    Create a noise matrix independently with np.random, then add it to the image.
    Clip result to [0, 255] and return as uint8.
    """
    rng = np.random.default_rng(seed)
    noise_matrix = rng.normal(loc=mean, scale=std, size=gray_img.shape)

    # Combine: noisy = original + noise
    noisy = gray_img.astype(np.float64) + noise_matrix
    noisy = np.clip(noisy, 0, 255).astype(np.uint8)
    return noisy, noise_matrix


# =============================================================================
# STEP 3 – Build a 5×5 box filter kernel manually
# =============================================================================

def make_box_filter(size=5):
    """
    A box (mean) filter: every coefficient = 1/(size*size).
    All 25 cells are equal weights → simple averaging.
    """
    return np.ones((size, size), dtype=np.float64) / (size * size)


# =============================================================================
# STEP 4 – Manual padding helpers (zero, mirror, replicate)
# =============================================================================

BORDER_MODES = {
    "Zero Padding":      cv2.BORDER_CONSTANT,   # pad with 0s
    "Mirror Padding":    cv2.BORDER_REFLECT,     # mirror pixels at the edge
    "Replicate Padding": cv2.BORDER_REPLICATE,  # repeat edge pixel
}


def apply_box_filter_with_padding(img, pad_mode_cv2, ksize=5):
    """
    Manually pad the image then apply the box filter kernel via cv2.filter2D
    (which internally uses the padded image).
    We pass borderType to cv2.filter2D so it handles the padding itself.
    """
    kernel = make_box_filter(ksize)
    return cv2.filter2D(img, ddepth=-1, kernel=kernel, borderType=pad_mode_cv2)


def apply_gaussian_filter_with_padding(img, sigma, pad_mode_cv2, ksize=5):
    """
    Apply cv2.GaussianBlur with a 5×5 kernel and given sigma.
    borderType controls the padding strategy.
    """
    return cv2.GaussianBlur(img, (ksize, ksize), sigmaX=sigma,
                            sigmaY=sigma, borderType=pad_mode_cv2)


# =============================================================================
# STEP 5 – Build the full results grid and display
# =============================================================================

def run_pipeline():
    # ── Images ──────────────────────────────────────────────────────────────
    original   = create_test_image(256)               # Step 1: grayscale
    noisy, _   = add_gaussian_noise(original)         # Step 2: noisy version

    sigma_values = [1, 3, 10]   # three different standard deviations

    # ── Figure layout ────────────────────────────────────────────────────────
    # Rows: [original | noisy] then for each sigma → [box ×3 pads | gauss ×3 pads]
    # Total rows = 2 + len(sigma_values) * 2
    n_rows = 2 + len(sigma_values) * 2
    n_cols = 4   # label col + 3 padding types

    fig = plt.figure(figsize=(18, n_rows * 3.2))
    fig.patch.set_facecolor("#1a1a2e")
    gs = gridspec.GridSpec(n_rows, n_cols, figure=fig,
                           hspace=0.5, wspace=0.25)

    cmap = "gray"

    def add_img(row, col, image, title, subtitle=""):
        ax = fig.add_subplot(gs[row, col])
        ax.imshow(image, cmap=cmap, vmin=0, vmax=255)
        ax.set_title(f"{title}\n{subtitle}", color="white",
                     fontsize=8, pad=4)
        ax.axis("off")
        return ax

    # ── Column headers ────────────────────────────────────────────────────────
    pad_labels = list(BORDER_MODES.keys())
    col_header_y = 1.02
    for ci, label in enumerate(["Original / Noisy"] + pad_labels):
        ax_h = fig.add_subplot(gs[0, ci])
        ax_h.set_visible(False)          # invisible placeholder for alignment

    # ── Row 0: Original ───────────────────────────────────────────────────────
    add_img(0, 0, original, "Original", "(synthetic grayscale)")
    # span remaining columns with noisy
    for ci in range(1, n_cols):
        add_img(0, ci, noisy, "Noisy Image", "(Gaussian noise σ=25)")

    # ── Row 1: Noise matrix visualised ───────────────────────────────────────
    _, noise_mat = add_gaussian_noise(original)
    noise_vis = np.clip(noise_mat + 128, 0, 255).astype(np.uint8)  # shift for vis
    add_img(1, 0, noise_vis, "Noise Matrix", "(shifted +128 for visibility)")
    for ci in range(1, n_cols):
        ax = fig.add_subplot(gs[1, ci])
        ax.set_visible(False)

    # ── Rows 2+: Box & Gaussian for each sigma ────────────────────────────────
    for si, sigma in enumerate(sigma_values):
        box_row  = 2 + si * 2
        gaus_row = box_row + 1

        # Left label cells
        for row, label in [(box_row, f"Box Filter\n5×5"),
                           (gaus_row, f"Gaussian\nσ = {sigma}")]:
            ax_lbl = fig.add_subplot(gs[row, 0])
            ax_lbl.text(0.5, 0.5, label, color="white",
                        ha="center", va="center", fontsize=11,
                        fontweight="bold", transform=ax_lbl.transAxes)
            ax_lbl.set_facecolor("#0f3460")
            ax_lbl.axis("off")

        # Three padding types
        for ci, (pad_name, pad_cv2) in enumerate(BORDER_MODES.items()):
            box_result  = apply_box_filter_with_padding(noisy, pad_cv2)
            gaus_result = apply_gaussian_filter_with_padding(noisy, sigma, pad_cv2)

            add_img(box_row,  ci + 1, box_result,  pad_name, f"Box 5×5")
            add_img(gaus_row, ci + 1, gaus_result, pad_name, f"Gaussian σ={sigma}")

    # ── Title & column-header text ────────────────────────────────────────────
    fig.suptitle(
        "Image Filtering Lab — Box & Gaussian Filters | Zero / Mirror / Replicate Padding",
        color="white", fontsize=13, fontweight="bold", y=0.995
    )

    # Draw column headers above the grid
    header_labels = ["Source", "Zero Padding", "Mirror Padding", "Replicate Padding"]
    for ci, hl in enumerate(header_labels):
        # Use figure-level text (approximate x positions)
        x_pos = 0.13 + ci * 0.225
        fig.text(x_pos, 0.972, hl, ha="center", color="#e94560",
                 fontsize=10, fontweight="bold")

    # ── Save & show ───────────────────────────────────────────────────────────
    out_path = "/mnt/user-data/outputs/filtering_results.png"
    plt.savefig(out_path, dpi=130, bbox_inches="tight",
                facecolor=fig.get_facecolor())
    print(f"Saved → {out_path}")
    plt.show()


# =============================================================================
# STEP 6 – Print kernel info for reference
# =============================================================================

def print_kernel_info():
    box_k = make_box_filter(5)
    gauss_k = cv2.getGaussianKernel(5, 1) @ cv2.getGaussianKernel(5, 1).T

    print("=" * 50)
    print("5×5 Box Filter Kernel (each cell = 1/25 ≈ 0.04):")
    print(np.round(box_k, 4))

    print("\n5×5 Gaussian Kernel (σ=1):")
    print(np.round(gauss_k, 4))
    print("Sum of Gaussian kernel (should = 1.0):", round(gauss_k.sum(), 6))
    print("=" * 50)


if __name__ == "__main__":
    print_kernel_info()
    run_pipeline()
