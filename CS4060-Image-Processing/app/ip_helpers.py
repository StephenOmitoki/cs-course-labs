"""
Helper functions for the CS4060 Image Processing app.

- Paths to the lab files (built from this file's location, so the app
  works no matter which folder Streamlit is started from).
- Loading the sample images and uploaded images.
- Loading function definitions straight from the lab scripts, so the app
  runs the original code instead of a copy.
"""

import ast
import importlib.util
from pathlib import Path

import cv2
import numpy as np
from skimage import data as sample_data

APP_DIR = Path(__file__).resolve().parent
COURSE_DIR = APP_DIR.parent
LABS_DIR = COURSE_DIR / "labs"
PRACTICE_DIR = COURSE_DIR / "practice"

MAX_SIDE = 512  # larger images are scaled down to keep the app fast


def low_contrast_camera():
    """
    The Camera photo with its gray levels squeezed into the range 95 to 160,
    so it looks flat and washed out. Used to show histogram equalization.
    """
    camera = sample_data.camera().astype(np.float64)
    return (95 + camera * (65.0 / 255.0)).astype(np.uint8)


# Sample images: public domain or CC0 photos that ship with scikit-image,
# plus one low-contrast image made in code from the Camera photo.
# Sources and licences are listed under "Image credits" in README.md.
SAMPLE_IMAGES = {
    "Camera (grayscale)": sample_data.camera,
    "Astronaut (colour)": sample_data.astronaut,
    "Coffee (colour)": sample_data.coffee,
    "Cat (colour)": sample_data.chelsea,
    "Rocket (colour)": sample_data.rocket,
    "Low contrast (made from Camera)": low_contrast_camera,
}


# ---------------------------------------------------------------------------
# Lab files
# ---------------------------------------------------------------------------

def lab_file(*parts):
    """Path to a file under labs/, e.g. lab_file('Lab4', '4060L4Q1B.py')."""
    return LABS_DIR.joinpath(*parts)


def practice_file(name):
    """Path to a file under practice/."""
    return PRACTICE_DIR / name


def read_source(path):
    """Return the text of a source file, or a short note if it is missing."""
    try:
        return Path(path).read_text(encoding="utf-8")
    except OSError:
        return "# File not found: " + str(path)


def load_functions_from_script(path, names):
    """
    Pull the named function definitions out of a lab script and run only
    those definitions. The rest of the script (which reads image files
    from disk and opens plot windows) is not executed.
    Returns a dict of name -> function.
    """
    tree = ast.parse(read_source(path), filename=str(path))
    wanted = [node for node in tree.body
              if isinstance(node, ast.FunctionDef) and node.name in names]
    module = ast.Module(body=wanted, type_ignores=[])
    namespace = {"np": np, "cv2": cv2}
    exec(compile(module, str(path), "exec"), namespace)
    return {name: namespace[name] for name in names if name in namespace}


def import_script(path, module_name):
    """Import a script that keeps its work inside functions and a __main__ guard."""
    spec = importlib.util.spec_from_file_location(module_name, str(path))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


# ---------------------------------------------------------------------------
# Images
# ---------------------------------------------------------------------------

def limit_size(img):
    """Scale an image down so its longest side is at most MAX_SIDE pixels."""
    h, w = img.shape[:2]
    longest = max(h, w)
    if longest <= MAX_SIDE:
        return img
    scale = MAX_SIDE / longest
    new_size = (max(1, int(w * scale)), max(1, int(h * scale)))
    return cv2.resize(img, new_size, interpolation=cv2.INTER_AREA)


def to_uint8(img):
    """Convert 16-bit or float images to 8-bit."""
    if img.dtype == np.uint8:
        return img
    if img.dtype == np.uint16:
        return (img // 257).astype(np.uint8)
    img = img.astype(np.float64)
    if img.max() <= 1.0:
        img = img * 255.0
    return np.clip(img, 0, 255).astype(np.uint8)


def load_sample(name):
    """Load a sample image as RGB (colour) or 2-D (grayscale) uint8."""
    return limit_size(to_uint8(SAMPLE_IMAGES[name]()))


def decode_upload(file_bytes, keep_alpha=False):
    """
    Decode uploaded image bytes into RGB, RGBA (if keep_alpha) or 2-D gray.
    Returns None if the bytes are not an image OpenCV can read.
    """
    buffer = np.frombuffer(file_bytes, dtype=np.uint8)
    img = cv2.imdecode(buffer, cv2.IMREAD_UNCHANGED)
    if img is None:
        return None
    img = to_uint8(img)
    if img.ndim == 2:
        return limit_size(img)
    if img.shape[2] == 4:
        if keep_alpha:
            return limit_size(cv2.cvtColor(img, cv2.COLOR_BGRA2RGBA))
        return limit_size(cv2.cvtColor(img, cv2.COLOR_BGRA2RGB))
    return limit_size(cv2.cvtColor(img, cv2.COLOR_BGR2RGB))


def to_rgb(img):
    """Return a 3-channel RGB copy of an image."""
    if img.ndim == 2:
        return cv2.cvtColor(img, cv2.COLOR_GRAY2RGB)
    if img.shape[2] == 4:
        return img[:, :, 0:3].copy()
    return img


def to_gray(img):
    """Same result as cv2.imread(path, 0) gives the lab scripts."""
    if img.ndim == 2:
        return img
    return cv2.cvtColor(to_rgb(img), cv2.COLOR_RGB2GRAY)


def show_ready(img):
    """Clip and convert any array to uint8 so st.image can show it."""
    return np.clip(img, 0, 255).astype(np.uint8)


def soft_round_alpha(h, w, radius_frac, feather):
    """
    Build an alpha channel (0-255) that is opaque inside an ellipse and fades
    out at the edge. Used to make a sample foreground with transparency.
    """
    yy, xx = np.mgrid[0:h, 0:w]
    cy, cx = h / 2.0, w / 2.0
    dist = np.sqrt(((yy - cy) / (h / 2.0)) ** 2 + ((xx - cx) / (w / 2.0)) ** 2)
    inner = radius_frac
    outer = min(1.5, radius_frac + feather)
    alpha = np.clip((outer - dist) / max(outer - inner, 1e-6), 0.0, 1.0)
    return (alpha * 255).astype(np.uint8)


def make_qr_scene(text, background_rgb, angle, qr_size=220):
    """
    Make a test photo for the QR lab: encode the text as a QR code with
    OpenCV, put it on a white card, place it on a photo and rotate the scene.
    Returns an RGB image, or None if the text cannot be encoded.
    """
    encoder = cv2.QRCodeEncoder.create()
    code = encoder.encode(text)
    if code is None or code.size == 0:
        return None
    code = cv2.resize(code, (qr_size, qr_size), interpolation=cv2.INTER_NEAREST)
    card = cv2.copyMakeBorder(code, 30, 30, 30, 30, cv2.BORDER_CONSTANT, value=255)
    card = cv2.cvtColor(card, cv2.COLOR_GRAY2RGB)

    scene = cv2.resize(to_rgb(background_rgb), (600, 420))
    ch, cw = card.shape[:2]
    top = (scene.shape[0] - ch) // 2
    left = (scene.shape[1] - cw) // 2
    scene[top:top + ch, left:left + cw] = card

    center = (scene.shape[1] / 2.0, scene.shape[0] / 2.0)
    matrix = cv2.getRotationMatrix2D(center, angle, 1.0)
    scene = cv2.warpAffine(scene, matrix, (scene.shape[1], scene.shape[0]),
                           borderMode=cv2.BORDER_REFLECT)
    return scene


def make_badge_rgba(size=320):
    """
    Draw a sample foreground with transparency: a gold star on a teal disc
    with "CS4060" across it. Everything outside the disc is transparent.
    Drawn at 4x size and scaled down so the edges are smooth.
    Returns an RGBA uint8 image.
    """
    scale = 4
    big = size * scale
    center = big // 2
    rgb = np.zeros((big, big, 3), dtype=np.uint8)
    alpha = np.zeros((big, big), dtype=np.uint8)

    # Teal disc with a darker ring
    radius = int(big * 0.47)
    cv2.circle(alpha, (center, center), radius, 255, -1)
    cv2.circle(rgb, (center, center), radius, (20, 110, 120), -1)
    cv2.circle(rgb, (center, center), int(radius * 0.9), (35, 160, 170), -1)

    # Gold five-point star
    angles = np.arange(10) * np.pi / 5 - np.pi / 2
    lengths = np.where(np.arange(10) % 2 == 0, radius * 0.78, radius * 0.33)
    points = np.stack([center + lengths * np.cos(angles),
                       center + lengths * np.sin(angles)], axis=1).astype(np.int32)
    cv2.fillPoly(rgb, [points], (245, 190, 40))

    # Course code across the middle
    font = cv2.FONT_HERSHEY_DUPLEX
    text = "CS4060"
    font_scale = big / 200.0
    thickness = max(2, big // 60)
    (tw, th), _ = cv2.getTextSize(text, font, font_scale, thickness)
    origin = (center - tw // 2, center + th // 2)
    cv2.putText(rgb, text, origin, font, font_scale, (30, 30, 40), thickness * 3, cv2.LINE_AA)
    cv2.putText(rgb, text, origin, font, font_scale, (255, 255, 255), thickness, cv2.LINE_AA)

    rgba = np.dstack([rgb, alpha])
    return cv2.resize(rgba, (size, size), interpolation=cv2.INTER_AREA)
