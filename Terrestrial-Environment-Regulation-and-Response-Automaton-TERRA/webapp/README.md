# T.E.R.R.A. Web Apps (Streamlit HITL Annotation & D.O.G. Vision Showcase)

This folder combines the Streamlit web applications and the missing trained YOLOv8n weights (`dog.pt`) and dependencies (`requirements.txt`, `packages.txt`, `.streamlit/config.toml`) from the team's repositories:

| File | Origin Repository | Purpose |
| :--- | :--- | :--- |
| [`annotateme.py`](./annotateme.py) | `UtkarshTripathiCv2/annotateedit` | 3-tab **YOLO Annotation Assistant** (`Image Upload`, `Live Video`, `Review & Export` with `data.yaml` generation) |
| [`workingautomaticannotatinonfinal.py`](./workingautomaticannotatinonfinal.py) | `UtkarshTripathiCv2/automaticannotationvscode` | 2-tab **YOLO Annotation Assistant** (`Image Upload` & `Live Webcam` -> `.zip` export) |
| [`automaticannotationpart1.py`](./automaticannotationpart1.py) | `UtkarshTripathiCv2/automaticannotationvscode` | CLI script for single-image detection & YOLO label saving (`--model dog.pt --image ...`) |
| [`iamannotating.py`](./iamannotating.py) | `UtkarshTripathiCv2/AUTOMATICANNOTATE` | Streamlined Streamlit HITL auto-annotator |
| [`milestone1STREAMLIT.PY`](./milestone1STREAMLIT.PY) | `UtkarshTripathiCv2/Project-D.O.G` | **D.O.G. Vision System** showcase (image/video/WebRTC detection + PDF analysis report) |
| [`detected.py`](./detected.py) | `UtkarshTripathiCv2/DOGstreamlit` | **D.O.G. Vision System** v2 with treatment & cure recommendations + PDF export |
| [`dog.pt`](./dog.pt) | `UtkarshTripathiCv2/AUTOMATICANNOTATE` & `DOGstreamlit` | Pre-trained YOLOv8n agricultural & safety weights |

## Setup & Run

```bash
pip install -r requirements.txt

# Run the HITL YOLO Annotation Assistant (3-tab version with Review & Export)
streamlit run annotateme.py

# Or run the D.O.G. Vision Detection Showcase
streamlit run milestone1STREAMLIT.PY
```
