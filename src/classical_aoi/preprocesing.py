import cv2
from pathlib import Path

def load_image(path):
    image = cv2.imread(str(path))
    if image is None:
        raise FileNotFoundError(f"Image not found at path: {path}")
    return image

def to_gray(image):
    return cv2.cvtColor(image, cv2.COLOR_BGR2GRAY)

def gaussian_filter(image, kernel_size=5):
    return cv2.GaussianBlur(image, (kernel_size, kernel_size), 0)

if __name__ == "__main__":
    image_path = Path("D:/Projects/wafer-defect-inspection/DeepPCB-master/fig/template.jpg")
    image = load_image(image_path)  
    gray = to_gray(image)
    filtered = gaussian_filter(gray)
    cv2.imwrite("D:/Projects/wafer-defect-inspection/DeepPCB-master/fig/gray.jpg", gray)
    cv2.imwrite("D:/Projects/wafer-defect-inspection/DeepPCB-master/fig/filtered.jpg", filtered)
    print("Processing complete. Images saved.")