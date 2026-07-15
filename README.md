# 🔥 Fire Detection & Alert System using IoT, Machine Learning and Computer Vision

An intelligent fire detection system that uses **Computer Vision (OpenCV)** and **Machine Learning concepts** to detect fire from real-time camera feeds or uploaded videos. The application instantly alerts users through **Telegram notifications** and plays an emergency alarm, enabling faster response to potential fire incidents.

---

## 📌 Project Overview

Traditional fire detection systems rely mainly on smoke or temperature sensors, which may delay detection in certain situations. This project leverages image processing techniques to identify visible flames from video streams, providing a faster and smarter fire detection solution.

The application is built using **Python** and **Streamlit**, allowing users to detect fire from:

- 📹 Live webcam feed
- 🎥 Uploaded video files

When fire is detected, the system:

- 🚨 Displays a Fire Detected warning
- 🔊 Plays an alert sound
- 📲 Sends an instant Telegram notification

---

## ✨ Features

- 🔥 Real-time fire detection using OpenCV
- 🎥 Video upload support
- 📷 Live webcam monitoring
- 🚨 Automatic fire alert detection
- 📲 Telegram notification integration
- 🔊 Emergency alarm sound
- 💻 Interactive Streamlit web interface
- ⚡ Lightweight and easy to run

---

## 🛠️ Tech Stack

| Category | Technologies |
|----------|--------------|
| Language | Python |
| Computer Vision | OpenCV |
| Numerical Computing | NumPy |
| Web Interface | Streamlit |
| Notifications | Telegram Bot API |
| Environment Variables | python-dotenv |
| Audio Alerts | playsound |

---

## 📂 Project Structure

```text
Fire-Detection-Extinguishing-using-IoT-ML/
│
├── fire_new.py                # Main Streamlit application
├── requirements.txt           # Python dependencies
├── alert_sound.mp3            # Alert sound
├── .env.example               # Environment variable template
├── .gitignore
└── README.md
```

---

## ⚙️ Installation

### 1. Clone the repository

```bash
git clone https://github.com/your-username/Fire-Detection-Extinguishing-using-IoT-ML.git
```

### 2. Navigate to the project

```bash
cd Fire-Detection-Extinguishing-using-IoT-ML
```

### 3. Install dependencies

```bash
pip install -r requirements.txt
```

---

## 🔐 Configure Telegram Notifications

Create a `.env` file (or update the existing one) with your Telegram Bot credentials.

```env
TELEGRAM_BOT_TOKEN=YOUR_BOT_TOKEN
TELEGRAM_CHAT_ID=YOUR_CHAT_ID
```

> **Note:** Update the code if required to load these values from the environment variables.

---

## ▶️ Run the Application

```bash
streamlit run fire_new.py
```

The application will open automatically in your browser.

---

## 🚀 How It Works

1. User selects either:
   - Real-Time Camera
   - Upload Video

2. Frames are captured continuously.

3. Each frame is converted from BGR to HSV color space.

4. Fire-colored regions are extracted using color thresholding.

5. Morphological operations reduce image noise.

6. Contours are detected.

7. If the detected flame area exceeds the threshold:
   - Fire alert is displayed.
   - Alarm sound is played.
   - Telegram notification is sent.

---

## 📷 Detection Workflow

```text
Camera / Video
        │
        ▼
Frame Extraction
        │
        ▼
HSV Color Conversion
        │
        ▼
Fire Color Segmentation
        │
        ▼
Noise Removal
        │
        ▼
Contour Detection
        │
        ▼
Fire Detected?
      │      │
     Yes     No
      │
      ▼
Alert Sound
Telegram Notification
Display Warning
```

---

## 📌 Future Enhancements

- Deep Learning-based fire detection (YOLOv8 / CNN)
- Smoke detection
- IoT sensor integration
- Automatic sprinkler activation
- Email and SMS notifications
- Firebase cloud logging
- Mobile application support
- Multiple camera monitoring

---

## 📊 Applications

- Smart Buildings
- Warehouses
- Factories
- Offices
- Residential Homes
- Forest Fire Monitoring
- Laboratories
- Industrial Safety Systems

---

## 👨‍💻 Author

**Abhishek Gunagi**

Bachelor of Engineering (Computer Science & Engineering)

---

## 📄 License

This project is intended for educational and research purposes.