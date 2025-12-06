#include "Display.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32

Display::Display() : _display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1) {
}

void Display::begin() {
    if (!_display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("SSD1306 allocation failed");
        for (;;);
    }
    _display.clearDisplay();
}

void Display::showBootMessage() {
    _display.setTextSize(1);
    _display.setTextColor(WHITE, BLACK);
    _display.setCursor(8, 0);
    _display.print("BT MIDI Controller");
    _display.setCursor(60, 13);
    _display.print("by");
    _display.setCursor(18, 24);
    _display.print("Daryl H.  v0.30");
    _display.display();
}

void Display::clear() {
    _display.clearDisplay();
}

void Display::drawInterface() {
    _display.clearDisplay();
    _display.setTextSize(1);
    _display.setTextColor(WHITE, BLACK);

    drawLines();

    _display.setCursor(75, 3);
    _display.print("CN:");
    _display.setCursor(102, 3);
    _display.print("Val:");

    _display.display();
}

void Display::drawLines() {
    _display.drawLine(0, 0, 128, 0, WHITE);    //Horizontal top
    _display.drawLine(0, 31, 70, 31, WHITE);   //Horizontal bottom
    _display.drawLine(0, 16, 70, 16, WHITE);   //Horizontal middle
    _display.drawLine(0, 0, 0, 32, WHITE);     //Vertical 1 left
    _display.drawLine(10, 0, 10, 32, WHITE);   //Vertical 2 left
    _display.drawLine(70, 0, 70, 32, WHITE);   //Vertical 3 middle
    _display.drawLine(97, 0, 97, 22, WHITE);   //Vertical 3 right 1
    _display.drawLine(127, 0, 127, 22, WHITE); //Vertical 3 right 2
    _display.drawLine(70, 22, 128, 22, WHITE); //Horizontal middle
}

void Display::updatePotValue(int value, int note, int potIndex, bool isMic, bool isVol) {
    _display.setCursor(103, 13);
    _display.print("   ");
    _display.setCursor(103, 13);
    _display.print(value);

    _display.setCursor(74, 13);
    _display.print("   ");
    _display.setCursor(74, 13);

    if (isMic) {
        _display.print("MIC");
    } else if (isVol) {
        _display.print("VOL");
    } else {
        _display.print(note);
    }
    _display.display();
}

void Display::clearPotValue() {
    _display.setCursor(103, 13);
    _display.print("   ");
    _display.setCursor(74, 13);
    _display.print("   ");
    _display.display();
}

void Display::printBankInfo(Banks& banks) {
    // Top Shift Print
    _display.setTextSize(1);
    _display.setTextColor(WHITE, BLACK);
    _display.setCursor(3, 5);
    _display.print(banks.getTopBank() + 1);
    _display.setCursor(14, 5);
    _display.print(" (");
    _display.print(banks.getTopRowOffset());
    _display.print("-");
    _display.print(banks.getTopRowOffset() + 4);
    _display.print(")");

    // Bottom Shift Print
    _display.setCursor(3, 20);
    _display.print(banks.getBottomBank() + 1);
    _display.setCursor(14, 20);
    _display.print("         ");
    _display.setCursor(14, 20);

    int startNote = banks.getBottomRowOffset();
    if (startNote >= 100) {
        _display.print("(");
    } else {
        _display.print(" (");
    }

    _display.print(startNote);
    _display.print("-");
    _display.print(startNote + 4);
    _display.print(")");

    _display.display();
}

void Display::showUsbStatus() {
    _display.setCursor(72, 25);
    _display.print("         ");
    _display.setCursor(88, 25);
    _display.print("USB");
    _display.display();
}

void Display::showBatteryStatus(int percent, float voltage) {
    _display.setTextSize(1);
    _display.setTextColor(WHITE, BLACK);
    _display.setCursor(72, 25);
    _display.print("    ");
    _display.setCursor(72, 25);
    _display.print(percent);
    _display.println("%");
    _display.setCursor(98, 25);
    _display.println("    ");
    _display.setCursor(98, 25);
    _display.print(voltage);
    _display.println("v");
    _display.display();
}
