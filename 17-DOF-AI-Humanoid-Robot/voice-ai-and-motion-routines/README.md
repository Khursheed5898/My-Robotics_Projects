Step 1: Create the Systemd Service File
Run this command to open the service configuration file:

Bash
sudo nano /etc/systemd/system/voicebot.service
Step 2: Paste the Service Configuration
Paste this exact block into the file:

Ini, TOML
[Unit]
Description=Pinky Voice Controlled LED Bot
After=network.target sound.target

[Service]
Type=simple
User=jack1
WorkingDirectory=/home/jack1
ExecStart=/usr/bin/python3 /home/jack1/led_voice_bot.py
Restart=always
RestartSec=5

[Install]
WantedBy=multi-user.target
Save and exit by pressing Ctrl + O, then Enter, then Ctrl + X.

Step 3: Enable and Start It
Run these three commands to activate it permanently on every boot:

Bash
sudo systemctl daemon-reload
sudo systemctl enable voicebot.service
sudo systemctl start voicebot.service
Step 4: Check if it's running
Run this command to verify everything is green and active:

Bash
sudo systemctl status voicebot.service
Once you see active (running), your project is fully complete! You can close PuTTY, unplug the Pi, and whenever you plug it back in, your voice-controlled robot will listen automatically!   
image_ebbd04.png
