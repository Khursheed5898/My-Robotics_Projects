# T.E.R.R.A. Streamlit Web Apps

Organized by functionality into dedicated modules sharing the trained `YOLOv8n` weights in [`models/dog.pt`](./models/dog.pt):

## 1. [`hitl-auto-annotation-app/`](./hitl-auto-annotation-app/) — Human-in-the-Loop Auto-Annotation

Reduces manual bounding-box annotation time by 10–20x via automated YOLO inference and `.zip` dataset export:

| File | Origin Repository | Purpose |
| :--- | :--- | :--- |
| [`annotateme.py`](./hitl-auto-annotation-app/annotateme.py) | `annotateedit` | 3-tab **YOLO Annotation Assistant** (`Image Upload`, `Live Video`, `Review & Export` with `data.yaml` generation) |
| [`workingautomaticannotatinonfinal.py`](./hitl-auto-annotation-app/workingautomaticannotatinonfinal.py) | `automaticannotationvscode` | 2-tab **YOLO Annotation Assistant** (`Image Upload` & `Live Webcam` -> `.zip` export) |
| [`iamannotating.py`](./hitl-auto-annotation-app/iamannotating.py) | `AUTOMATICANNOTATE` | Streamlined Streamlit HITL auto-annotator |
| [`automaticannotationpart1.py`](./hitl-auto-annotation-app/automaticannotationpart1.py) | `automaticannotationvscode` | CLI single-image auto-annotation script (`--model ... --image ...`) |

## 2. [`crop-detection-showcase-app/`](./crop-detection-showcase-app/) — Crop & Hazard Detection Showcase

Live agricultural disease, pest, and hazard detection showcase with downloadable PDF reports:

| File | Origin Repository | Purpose |
| :--- | :--- | :--- |
| [`milestone1STREAMLIT.PY`](./crop-detection-showcase-app/milestone1STREAMLIT.PY) | `Project-D.O.G` | **D.O.G. Vision System** showcase (image, video, WebRTC live feed + PDF analysis report) |
| [`detected.py`](./crop-detection-showcase-app/detected.py) | `DOGstreamlit` | **D.O.G. Vision System** v2 with treatment & cure recommendations + PDF export |

## Setup & Run

Run from inside `streamlit-apps/` so Streamlit picks up [`.streamlit/config.toml`](./.streamlit/config.toml):

```bash
pip install -r requirements.txt

# Run the HITL YOLO Annotation Assistant (3-tab version)
streamlit run hitl-auto-annotation-app/annotateme.py

# Or run the Crop Detection Showcase
streamlit run crop-detection-showcase-app/milestone1STREAMLIT.PY
```
