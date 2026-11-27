
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <Fonts/FreeSansBold9pt7b.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_SDA 21
#define OLED_SCL 22
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    -1
);

const char* messages[] = {
    "MERRY",
    "CHRISTMAS",
    "HAPPY",
    "NEW YEAR!"
};

int frame = 0;

// Draw centered text
void drawCenteredText(const char* text, int top)
{
    int16_t x1, y1;
    uint16_t w, h;

    display.getTextBounds(
        text, 0, 0,
        &x1, &y1, &w, &h
    );

    int x = (SCREEN_WIDTH - w) / 2 - x1;
    int y = top - y1;

    display.setCursor(x, y);
    display.print(text);
}

// Draw a sparkling star
void drawStar(int x, int y, bool bright)
{
    if (bright)
    {
        display.drawPixel(x, y, SSD1306_WHITE);
        display.drawFastHLine(x - 2, y, 5, SSD1306_WHITE);
        display.drawFastVLine(x, y - 2, 5, SSD1306_WHITE);
    }
    else
    {
        display.drawPixel(x, y, SSD1306_WHITE);
    }
}

// Initialize OLED
void setup()
{
    Serial.begin(115200);

    Wire.begin(OLED_SDA, OLED_SCL);

    if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS))
    {
        Serial.println("OLED not found!");
        while (true);
    }

    display.setTextColor(SSD1306_WHITE);
    display.setFont(&FreeSansBold9pt7b);

    Serial.println("Christmas Animation Started!");
}

// Animation loop
void loop()
{
    display.clearDisplay();

    // Calculate text height
    int16_t x1, y1;
    uint16_t w, h;

    display.getTextBounds(
        "CHRISTMAS", 0, 0,
        &x1, &y1, &w, &h
    );

    int gap = 3;
    int totalHeight = (h * 4) + (gap * 3);
    int top = (SCREEN_HEIGHT - totalHeight) / 2;

    // Display greeting
    for (int i = 0; i < 4; i++)
    {
        drawCenteredText(messages[i], top);
        top += h + gap;
    }

    // Twinkling stars
    drawStar(7, 9, frame % 2 == 0);
    drawStar(120, 8, frame % 3 == 0);
    drawStar(8, 55, frame % 3 == 1);
    drawStar(120, 55, frame % 2 == 1);

    // Falling snow on the sides
    for (int i = 0; i < 5; i++)
    {
        int snowY = (frame * 2 + i * 13) % 64;

        int leftX = 15 + (i % 2) * 5;
        int rightX = 108 + (i % 2) * 5;

        display.drawPixel(leftX, snowY, SSD1306_WHITE);
        display.drawPixel(rightX, snowY, SSD1306_WHITE);
    }

    // Update OLED
    display.display();

    frame++;

    delay(150);
}
