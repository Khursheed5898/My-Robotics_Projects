import os
import sys

# --- OS-Level Silence for C-Level ALSA/JACK Logs ---
sys.stdout.flush()
stderr_fd = sys.stderr.fileno()
saved_stderr_fd = os.dup(stderr_fd)
devnull = os.open(os.devnull, os.O_WRONLY)
os.dup2(devnull, stderr_fd)
os.close(devnull)
# ---------------------------------------------------

import speech_recognition as sr
import RPi.GPIO as GPIO
import time

# Pin Definitions (BCM numbering)
LED_PUSHUPS = 23
LED_EXERCISE = 24

# Setup GPIO mode
GPIO.setmode(GPIO.BCM)
GPIO.setwarnings(False)
GPIO.setup(LED_PUSHUPS, GPIO.OUT, initial=GPIO.LOW)
GPIO.setup(LED_EXERCISE, GPIO.OUT, initial=GPIO.LOW)

r = sr.Recognizer()
mic = sr.Microphone()

print("🎙️ Voice Bot Active... Say 'Hey Pinky' to begin.")

is_active = False
session_timer = 0
SESSION_TIMEOUT = 15  # 15 seconds active window after saying 'Pinky'

try:
    while True:
        try:
            with mic as source:
                r.adjust_for_ambient_noise(source, duration=0.3)
                audio = r.listen(source, timeout=5, phrase_time_limit=6)
                
            text = r.recognize_google(audio).lower()
            print(f"Heard: '{text}'")
            
            # Check if wake word is mentioned
            if "pinky" in text:
                is_active = True
                session_timer = time.time()
                print("✨ Pinky is awake! Listening for your command...")

            # Check if session has expired
            if is_active and (time.time() - session_timer > SESSION_TIMEOUT):
                is_active = False
                print("💤 Session timed out. Say 'Hey Pinky' to wake up.")
                continue

            # Process commands if active OR if wake word was just said in this phrase
            if is_active or "pinky" in text:
                # Keep session alive
                session_timer = time.time()
                
                # --- PUSHUPS COMMANDS ---
                if any(w in text for w in ["pushup", "push up", "push ups"]):
                    if any(stop_word in text for stop_word in ["drop", "stop", "off", "cancel", "turn off"]):
                        print(">>> Turning OFF Pushups LED (GPIO 23)")
                        GPIO.output(LED_PUSHUPS, GPIO.LOW)
                    else:
                        print(">>> Executing Pushups! Lighting GPIO 23...")
                        GPIO.output(LED_PUSHUPS, GPIO.HIGH)
                        
                # --- EXERCISE COMMANDS ---
                elif any(w in text for w in ["exercise", "excersise", "workout"]):
                    if any(stop_word in text for stop_word in ["drop", "stop", "off", "cancel", "turn off"]):
                        print(">>> Turning OFF Exercise LED (GPIO 24)")
                        GPIO.output(LED_EXERCISE, GPIO.LOW)
                    else:
                        print(">>> Executing Exercise! Lighting GPIO 24...")
                        GPIO.output(LED_EXERCISE, GPIO.HIGH)
                        
        except sr.UnknownValueError:
            pass
        except sr.RequestError as e:
            print(f"Network error connecting to speech service; {e}")
            time.sleep(1)
        except sr.WaitTimeoutError:
            pass
            
except KeyboardInterrupt:
    print("\nExiting program...")
finally:
    GPIO.cleanup()
