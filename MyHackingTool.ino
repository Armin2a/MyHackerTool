#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "WiFi.h"

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
// The pins for I2C are defined by the Wire-library. 
// On an arduino UNO:       A4(SDA), A5(SCL)
// On an arduino MEGA 2560: 20(SDA), 21(SCL)
// On an arduino LEONARDO:   2(SDA),  3(SCL), ...
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
int n = 0;
int selectedNetwork = 0;
int firstVisible = 0;
int networksPerPage = 3;

int lastNextState = HIGH;
int lastPrevState = HIGH;

unsigned long lastNextTime = 0;
unsigned long lastPrevTime = 0;

bool menuNeedsRedraw = true;

void setup() {
  Serial.begin(115200);

  pinMode(14, INPUT_PULLUP);
  pinMode(16, INPUT_PULLUP);

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  
  // Show initial display buffer contents on the screen --
  // the library initializes this with an Adafruit splash screen.
  display.display();
  delay(2000); // Pause for 2 seconds

  // Clear the buffer
  display.clearDisplay();

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);
 
  // Show the display buffer on the screen. You MUST call display() after
  // drawing commands to make them visible on screen!
  Serial.println("Setup done");

  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 28);
  display.println("Setup done!");
  display.display();
  delay(1000);
  display.clearDisplay();

  Serial.println("Scan start");

  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 28);
  display.println("Scan start");
  display.display();
 
  n = WiFi.scanNetworks();

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 28);
  display.println("Scan done!");
  display.display();

  // if (n == 0) {
  //   display.clearDisplay();
  //   display.setTextSize(1);
  //   display.setTextColor(WHITE);
  //   display.setCursor(0, 28);
  //   display.println("no networks found");
  //   display.display();
  // } else {
  //     display.clearDisplay();
  //     display.setTextSize(1);
  //     display.setTextColor(WHITE);
  //     display.setCursor(0, 0);
  //     display.println(n);

  //     display.setTextSize(1);
  //     display.setTextColor(WHITE);
  //     display.setCursor(5, 0);
  //     display.println("networks found");

  //     display.display();

  //     int page = 0;
      

  //     for (int i = 0; i < n; i += networksPerPage) {

  //       display.clearDisplay();
  //       display.setTextSize(1);
  //       display.setTextColor(WHITE);
  //       display.setCursor(0, 0);

  //       display.println("WiFi Networks:");

  //       for (int j = i; j < i + networksPerPage && j < n; j++) {

  //         display.print(j + 1);
  //         display.print(". ");
  //         String name = WiFi.SSID(j);

  //         int maxChars = 17;

  //         if (name.length() > maxChars) {
  //             int removeCount = name.length() - maxChars + 3;

  //             name = "..." + name.substring(removeCount);
  //         }

  //         display.println(name);

  //         display.print("   ");
  //         display.print(WiFi.RSSI(j));
  //         display.println(" dBm");
  //       }

  //       display.display();
  //       delay(10000);
  //     }
  // // display.display() is NOT necessary after every single drawing command,
  // // unless that's what you want...rather, you can batch up a bunch of
  // // drawing operations and then update the screen all at once by calling
  // // display.display(). These examples demonstrate both approaches...
  // }

}

void drawMenu() {

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(0, 0);
  display.println("WiFi Networks:");

  for (int i = firstVisible;
       i < firstVisible + networksPerPage && i < n;
       i++) {

    int y = 16 + (i - firstVisible) * 16;

    display.setCursor(0, y);

    if (i == selectedNetwork) {
      display.print("> ");
    } else {
      display.print("  ");
    }

    String name = WiFi.SSID(i);

    int maxChars = 17;

    if (name.length() > maxChars) {
      int removeCount = name.length() - maxChars + 3;
      name = "..." + name.substring(removeCount);
    }

    display.println(name);

    display.setCursor(12, y + 8);
    display.print(WiFi.RSSI(i));
    display.println(" dBm");
  }

  display.display();
}

void loop() {
  int NextButtonState = digitalRead(14);

  if (NextButtonState == LOW && lastNextState == HIGH) {

    if (millis() - lastNextTime > 200) {

      selectedNetwork++;
      Serial.println(selectedNetwork);

      if (selectedNetwork >= n) {
        selectedNetwork = 0;
      }

      lastNextTime = millis();
    }
  }

  lastNextState = NextButtonState;

  int PrevButtonState = digitalRead(16);

  if (PrevButtonState == LOW && lastPrevState == HIGH) {

    if (millis() - lastPrevTime > 200) {
      if (selectedNetwork > 0) {
        selectedNetwork--;
      }
      
      Serial.println(selectedNetwork);

      if (selectedNetwork >= n) {
        selectedNetwork = 0;
      }

      lastPrevTime = millis();
    }
  }

  lastPrevState = PrevButtonState;

  if (selectedNetwork < firstVisible) {
    firstVisible = selectedNetwork;
  }

  if (selectedNetwork >= firstVisible + networksPerPage) {
      firstVisible = selectedNetwork - networksPerPage + 1;
  }

  menuNeedsRedraw = true;

  if (menuNeedsRedraw) {
    drawMenu();
    menuNeedsRedraw = false;
  }

}
