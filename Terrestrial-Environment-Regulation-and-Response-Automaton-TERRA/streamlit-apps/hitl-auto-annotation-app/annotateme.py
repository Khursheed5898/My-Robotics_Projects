import streamlit as st
import cv2
import numpy as np
from ultralytics import YOLO
from PIL import Image
import os
import tempfile
import shutil
import zipfile
import pandas as pd  # Import pandas

# --- Configuration ---
st.set_page_config(
    page_title="YOLO Annotation Assistant",
    page_icon="🤖",
    layout="wide",
    initial_sidebar_state="expanded"
)

# --- Model Loading ---
@st.cache_resource
def load_yolo_model(model_path):
    """Loads the YOLO model from the specified path, caching it for performance."""
    try:
        model = YOLO(model_path)
        return model
    except Exception as e:
        st.error(f"Error loading model '{model_path}': {e}")
        st.error("Please ensure the model path is correct and the file is accessible.")
        return None

# --- Core Processing Function ---
def process_frame(frame, model):
    """
    Performs object detection on a single frame (image) and returns the annotated frame
    and a list of YOLO-formatted label strings.
    """
    # verbose=False silences the console output from YOLO
    results = model(frame, verbose=False)
    result = results[0]
    
    # .plot() draws the bounding boxes and labels on the frame
    annotated_frame = result.plot()
    
    labels = []
    if len(result.boxes) > 0:
        # Get normalized xywh boxes
        boxes = result.boxes.xywhn
        # Get class IDs
        classes = result.boxes.cls
        
        for i in range(len(boxes)):
            class_id = int(classes[i])
            x_center, y_center, width, height = boxes[i]
            # Format as "class_id x_center y_center width height"
            labels.append(f"{class_id} {x_center:.6f} {y_center:.6f} {width:.6f} {height:.6f}")
            
    return annotated_frame, labels

# --- Session State Initialization ---
if 'processed_data' not in st.session_state:
    # This list will store dicts:
    # {'original_image': PIL.Image, 'labels': list[str], 'filename': str}
    st.session_state.processed_data = []

# --- UI Sidebar ---
with st.sidebar:
    st.title("⚙️ Configuration")
    
    DEFAULT_MODEL = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "models", "dog.pt"))
    model_path = st.text_input("YOLO Model Path (.pt)", DEFAULT_MODEL)
    
    # Load the model. It's cached, so this is fast after the first load.
    model = load_yolo_model(model_path)

    if model:
        st.success(f"Model '{model_path}' loaded successfully.")
        st.subheader("Model Classes")
        if model.names:
            # Convert dict_items to a Pandas DataFrame to set column names
            class_df = pd.DataFrame(model.names.items(), columns=["Class ID", "Name"])
            # Display the DataFrame, removing the unsupported 'header' argument
            st.dataframe(class_df, use_container_width=True)
        else:
            st.info("This model does not have class names embedded.")
    else:
        st.error("Model could not be loaded. Please check the path.")

# --- Main App Interface ---
st.title("🤖 YOLO Annotation Assistant")
st.write("Upload images or use your webcam to detect objects. Review and remove unwanted images, then download your complete YOLO dataset as a zip file.")

tab1, tab2, tab3 = st.tabs([
    "🖼️ Image Upload", 
    "📹 Live Video", 
    "📦 Review & Export"
])

# --- Image Upload Tab ---
with tab1:
    st.header("Upload Image Files")
    if not model:
        st.warning("Please load a model in the sidebar to begin.")
        st.stop()

    uploaded_files = st.file_uploader(
        "Choose one or more images...",
        type=["jpg", "jpeg", "png"],
        accept_multiple_files=True
    )
    
    if uploaded_files:
        st.info(f"Processing {len(uploaded_files)} images...")
        
        # Use columns to show original and annotated side-by-side
        col1, col2 = st.columns(2)
        
        for uploaded_file in uploaded_files:
            original_image = Image.open(uploaded_file).convert("RGB")
            
            # Convert PIL Image (RGB) to NumPy array (BGR) for OpenCV
            frame_rgb = np.array(original_image)
            frame_bgr = cv2.cvtColor(frame_rgb, cv2.COLOR_RGB2BGR)

            annotated_frame, labels = process_frame(frame_bgr, model)
            
            # Convert annotated frame (BGR) back to RGB for Streamlit display
            annotated_frame_rgb = cv2.cvtColor(annotated_frame, cv2.COLOR_BGR2RGB)

            with col1:
                st.image(original_image, caption=f"Original: {uploaded_file.name}", use_container_width=True)
            with col2:
                st.image(annotated_frame_rgb, caption=f"Annotated: {uploaded_file.name}", use_container_width=True)

            # Store results in session state
            st.session_state.processed_data.append({
                'original_image': original_image,
                'labels': labels,
                'filename': uploaded_file.name
            })
        
        st.success(f"Processed and added {len(uploaded_files)} images to the collection.")
        st.info("Navigate to the 'Review & Export' tab to see your collection and download.")

# --- Live Video Tab ---
with tab2:
    st.header("Live Webcam Feed")
    if not model:
        st.warning("Please load a model in the sidebar to begin.")
        st.stop()
        
    run = st.checkbox('Start Webcam', key='run_webcam')
    
    if run:
        FRAME_WINDOW = st.image([])
        camera = cv2.VideoCapture(0)
        
        if not camera.isOpened():
            st.error("Could not open webcam. Please grant browser permission.")
        else:
            # Add a button to capture frames
            if st.button("📸 Capture & Add Frame"):
                success, frame_bgr = camera.read()
                if success:
                    # Process the frame to get annotations and labels
                    annotated_frame, labels = process_frame(frame_bgr, model)
                    
                    # Convert the *original* captured frame to PIL Image for storage
                    frame_rgb = cv2.cvtColor(frame_bgr, cv2.COLOR_BGR2RGB)
                    original_image = Image.fromarray(frame_rgb)
                    
                    # Create a unique filename
                    timestamp = f"frame_{len(st.session_state.processed_data) + 1}.jpg"
                    
                    # Add to session state
                    st.session_state.processed_data.append({
                        'original_image': original_image,
                        'labels': labels,
                        'filename': timestamp
                    })
                    st.success(f"Frame '{timestamp}' captured and added!")
                    
                    # Display the *annotated* frame in the window
                    annotated_frame_rgb = cv2.cvtColor(annotated_frame, cv2.COLOR_BGR2RGB)
                    FRAME_WINDOW.image(annotated_frame_rgb)
                else:
                    st.error("Failed to capture frame from webcam.")

            # Main loop to display live feed
            while run:
                success, frame_bgr = camera.read()
                if not success:
                    st.error("Failed to capture frame from webcam.")
                    break
                
                # Process and display the frame
                annotated_frame, _ = process_frame(frame_bgr, model)
                annotated_frame_rgb = cv2.cvtColor(annotated_frame, cv2.COLOR_BGR2RGB)
                FRAME_WINDOW.image(annotated_frame_rgb)
        
            camera.release()
            st.write("Webcam stopped.")
            
# --- Review & Export Tab ---
with tab3:
    st.header("Review & Export")

    if not st.session_state.processed_data:
        st.info("You have no items in your collection. Upload images or capture frames to begin.")
        st.stop()

    st.info(f"You have {len(st.session_state.processed_data)} items in your collection.")
    st.markdown("---")

    # --- 1. Dataset Configuration ---
    st.subheader("1. Dataset Configuration")
    dataset_name = st.text_input("Enter Dataset Name", "my_dataset")
    
    generate_yaml = st.checkbox("Include data.yaml file", value=True)
    class_names_input = ""
    
    if generate_yaml:
        default_names = ""
        if model and model.names:
            # Pre-fill with class names from the loaded model
            default_names = "\n".join(model.names.values())
        else:
            default_names = "class1\nclass2\n..."
            st.warning("Could not auto-detect class names from model. Please define them manually below.")
            
        class_names_input = st.text_area(
            "Class Names (one per line)", 
            value=default_names, 
            height=150,
            help="Ensure this list is in the correct order and matches the class IDs from your model."
        )

    st.markdown("---")

    # --- 2. Prepare & Download ---
    st.subheader("2. Prepare & Download Dataset")
    
    if st.button(f"📦 Prepare & Download '{dataset_name}.zip'"):
        with st.spinner("Zipping your dataset... Please wait."):
            # Use a temporary directory
            with tempfile.TemporaryDirectory() as tmpdir:
                # Create root, images, and labels directories
                dataset_root = os.path.join(tmpdir, dataset_name)
                images_dir = os.path.join(dataset_root, 'images')
                labels_dir = os.path.join(dataset_root, 'labels')
                os.makedirs(images_dir, exist_ok=True)
                os.makedirs(labels_dir, exist_ok=True)
                
                # --- Save Images and Labels ---
                for data in st.session_state.processed_data:
                    original_image = data['original_image']
                    labels = data['labels']
                    base_filename = data['filename']
                    
                    # Save image
                    img_path = os.path.join(images_dir, base_filename)
                    original_image.save(img_path)
                    
                    # Save labels
                    if labels:
                        label_filename = os.path.splitext(base_filename)[0] + '.txt'
                        label_path = os.path.join(labels_dir, label_filename)
                        with open(label_path, 'w') as f:
                            f.write("\n".join(labels))

                # --- Generate data.yaml (if requested) ---
                if generate_yaml:
                    class_names_list = [name.strip() for name in class_names_input.split("\n") if name.strip()]
                    num_classes = len(class_names_list)
                    
                    yaml_content = f"""
# YOLO dataset configuration file
# This file is designed to be placed INSIDE the '{dataset_name}' folder
# after unzipping.

path: .  # dataset root (relative to this file)
train: images  # train images (relative to 'path')
val: images    # val images (relative to 'path')
# Note: You will need to manually split your data into train/val sets
# and update your 'train' and 'val' paths accordingly if you create subfolders.

# Classes
nc: {num_classes}
names: {class_names_list}
"""
                    yaml_path = os.path.join(dataset_root, 'data.yaml')
                    with open(yaml_path, 'w') as f:
                        f.write(yaml_content)

                # --- Create Zip file ---
                # The path for the archive should be *outside* the folder being zipped
                zip_path = os.path.join(tmpdir, f"{dataset_name}")
                shutil.make_archive(zip_path, 'zip', dataset_root)
                
                zip_filename = f"{dataset_name}.zip"
                zip_file_path = f"{zip_path}.zip"

                # Provide the zip file for download
                with open(zip_file_path, "rb") as fp:
                    st.download_button(
                        label="✅ Download Complete! Click here.",
                        data=fp,
                        file_name=zip_filename,
                        mime="application/zip",
                        key='download_zip_button'
                    )
        st.success("Zip file prepared successfully!")

    st.markdown("---")
    
    # --- 3. Review & Remove Items ---
    st.subheader("3. Review & Remove Items")
    
    if st.button("🗑️ Clear All Collected Data"):
        st.session_state.processed_data = []
        st.rerun()

    st.warning("Clicking 'Remove' is permanent for this session.")
    
    indices_to_remove = []
    
    # Display in a responsive grid
    cols_per_row = 4
    cols = st.columns(cols_per_row)
    
    for i, data in enumerate(st.session_state.processed_data):
        with cols[i % cols_per_row]:
            st.image(data['original_image'], caption=data['filename'], use_container_width=True)
            
            # Create a unique key for each button
            if st.button(f"Remove", key=f"remove_{i}"):
                indices_to_remove.append(i)

    # Remove items *after* iterating, in reverse order to avoid index issues
    if indices_to_remove:
        for index in sorted(indices_to_remove, reverse=True):
            st.session_state.processed_data.pop(index)
        st.rerun()

