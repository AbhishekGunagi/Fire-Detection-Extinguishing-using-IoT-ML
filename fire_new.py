import streamlit as st
import cv2
import numpy as np
import tempfile
import time
import requests
import os
from dotenv import load_dotenv
from playsound import playsound
import threading

load_dotenv() # Load environment variables from .env file

# ====== Telegram Bot Configuration ======
TELEGRAM_BOT_TOKEN = 'TELEGRAM BOT TOKEN HERE'  # Replace with your actual bot token
TELEGRAM_CHAT_ID = 'TELEGRAM CHAT ID HERE'  # Replace with your actual chat ID

def send_telegram_message(message):
    url = f'https://api.telegram.org/bot{TELEGRAM_BOT_TOKEN}/sendMessage'
    data = {'chat_id': TELEGRAM_CHAT_ID, 'text': message}
    requests.post(url, data=data)

def play_alert_sound():
    playsound('alert_sound.mp3')  # Ensure you have an alert sound file in the same directory

# ====== Fire Detection Logic using Color Filtering (Simple Heuristic) ======
def detect_fire(frame):
    # Convert to HSV for better color segmentation
    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)

    # Define better yellow-orange fire-like range
    lower_bound = np.array([10, 100, 100])
    upper_bound = np.array([30, 255, 255])

    # Mask for fire-like regions
    mask = cv2.inRange(hsv, lower_bound, upper_bound)

    # Optional: apply morphological operations to reduce noise
    kernel = np.ones((5, 5), np.uint8)
    mask = cv2.morphologyEx(mask, cv2.MORPH_OPEN, kernel)
    mask = cv2.dilate(mask, kernel, iterations=2)

    # Find contours in the mask
    contours, _ = cv2.findContours(mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    fire_detected = False

    for contour in contours:
        area = cv2.contourArea(contour)
        if area > 1500:  # adjust threshold for flame size
            fire_detected = True
            # Draw the contour for visualization
            cv2.drawContours(frame, [contour], -1, (0, 0, 255), 2)

    return fire_detected


# ====== Process Video for Fire Detection ======
def process_video(video_source):
    cap = cv2.VideoCapture(video_source)
    stframe = st.empty()
    fire_alerted = False

    while cap.isOpened():
        ret, frame = cap.read()
        if not ret:
            break

        resized_frame = cv2.resize(frame, (640, 480))
        fire_detected = detect_fire(resized_frame)

        if fire_detected:
            cv2.putText(resized_frame, "FIRE DETECTED!", (10, 50), cv2.FONT_HERSHEY_SIMPLEX, 1.5, (0, 0, 255), 4)
            if not fire_alerted:
                fire_alerted = True
                threading.Thread(target=play_alert_sound).start()
                threading.Thread(target=send_telegram_message, args=("🔥 Fire Detected in the Video Stream!",)).start()

        stframe.image(resized_frame, channels="BGR")
        time.sleep(0.03)

    cap.release()

# ====== Streamlit App Layout ======
st.title("🔥 Fire Detection System (OpenCV + Streamlit)")
option = st.radio("Choose input type:", ["Real-Time Camera", "Upload Video"])

if option == "Real-Time Camera":
    if st.button("Start Camera Detection"):
        process_video(0)

elif option == "Upload Video":
    uploaded_file = st.file_uploader("Upload a video", type=["mp4", "avi", "mov"])
    if uploaded_file is not None:
        tfile = tempfile.NamedTemporaryFile(delete=False)
        tfile.write(uploaded_file.read())
        if st.button("Start Detection"):
            process_video(tfile.name)
