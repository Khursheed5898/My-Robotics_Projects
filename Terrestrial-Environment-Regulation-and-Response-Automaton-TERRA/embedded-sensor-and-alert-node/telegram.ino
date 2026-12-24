#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>

// --- Network Credentials ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// --- Telegram Bot Credentials ---
// Get Bot Token from @BotFather and Chat ID from @myidbot
#define BOTtoken "YOUR_TELEGRAM_BOT_TOKEN"
#define CHAT_ID "YOUR_TELEGRAM_CHAT_ID"

// --- Hardware Pins ---
const int BUTTON_PIN = 12; // ESP32 GPIO pin connected to the button

// --- Variables ---
int lastButtonState = HIGH; // Assumes INPUT_PULLUP (HIGH when unpressed)
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50; // 50ms debounce time

WiFiClientSecure client;
UniversalTelegramBot bot(BOTtoken, client);

void setup() {
  Serial.begin(115200);

  // Configure button pin with internal pull-up resistor
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // Connect to Wi-Fi
  Serial.print("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  
  // SECURE LAYER: Required for ESP32 to connect to Telegram servers
  client.setInsecure(); 

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);

  // Check if the button state has changed
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
    
    // If the button is pressed (LOW because of INPUT_PULLUP)
    if (reading == LOW) {
      Serial.println("Button pressed! Sending message...");
      
      if (bot.sendMessage(CHAT_ID, "⚠️ Alert: The button on your ESP32 was pressed!", "")) {
        Serial.println("Telegram message sent successfully!");
      } else {
        Serial.println("Failed to send Telegram message.");
      }
    }
  }

  lastButtonState = reading;
}
