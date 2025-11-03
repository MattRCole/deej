#include <hidgeneric.h>

// CONSTANTS
const int NUM_SLIDERS = 5;

const char WIFI_SSID[] = "EXAMPLE";
const char WIFI_PASSWORD[] = "EXAMPLE";

const char WS_ENDPOINT[] = "/ws";
const char WS_HOSTNAME[] = "deej";
const uint WS_PORT = 80;
const unsigned int WS_MIN_PUBLISH_TIME = 50; // 50ms
const unsigned int WS_CLEANUP_INTERVAL = 1000; // 1s

// GLOBALS

const int analogInputs[NUM_SLIDERS] = {9, 10, 11, 12, 13};
int analogSliderValues[NUM_SLIDERS];
int oldAnalogSliderValues[NUM_SLIDERS];
bool sliderChange[NUM_SLIDERS];
unsigned long lastPublishTime = 0;
unsigned long lastClientCleanup = 0;

// WiFiClient wifiClient;
// AsyncWebServer webServer(WS_PORT);
// AsyncWebSocket webSocket(WS_ENDPOINT);

// FNS



void setup()
{
  for (int i = 0; i < NUM_SLIDERS; i++)
  {
    pinMode(analogInputs[i], INPUT);
  }

  Serial.begin(9600);

}

bool shouldUpdateSliders()
{
  bool atLeastOneSliderChange = false;
  for (int i = 0; i < NUM_SLIDERS; i++)
  {
    if (sliderChange[i])
    {
      atLeastOneSliderChange = true;
      break;
    }
  }
  return atLeastOneSliderChange && millis() - lastPublishTime >= WS_MIN_PUBLISH_TIME;
}

void loop()
{
  updateSliderValues();
  if (shouldUpdateSliders()) {
    printSliderValues(); // For debug
    Serial.printf("Sending update to %d clients\r\n", webSocket.count());
    sendSliderValues();
  }
  delay(10);
}

void updateSliderValues()
{
  for (int i = 0; i < NUM_SLIDERS; i++)
  {
    analogSliderValues[i] = (int)(analogRead(analogInputs[i]));
    const int totalChange = (int)oldAnalogSliderValues[i] - (int)analogSliderValues[i];

    const bool significantSliderChange = totalChange <= -40 || totalChange >= 40;

    if (significantSliderChange)
    {
      oldAnalogSliderValues[i] = analogSliderValues[i];
      sliderChange[i] = true;
    }
  }
}

void sendSliderValues()
{
  String builtString = String("");

  for (int i = 0; i < NUM_SLIDERS; i++)
  {
    // since we're sending the values, clear out all changes
    sliderChange[i] = false;

    builtString += String((int)analogSliderValues[i]);

    if (i < NUM_SLIDERS - 1)
    {
      builtString += String("|");
    }
  }
  lastPublishTime = millis();
  // webSocket.textAll(builtString);
  // TODO: HID STUFF GOES HERE
}

void printSliderValues()
{
  for (int i = 0; i < NUM_SLIDERS; i++)
  {
    String printedString = String("Slider #") + String(i + 1) + String(": ") + String(analogSliderValues[i]) + String(" mV, ") + String("Changed: ") + String(sliderChange[i]);
    Serial.write(printedString.c_str());

    if (i < NUM_SLIDERS - 1)
    {
      Serial.write(" | ");
    }
    else
    {
      Serial.write("\n");
    }
  }
}

