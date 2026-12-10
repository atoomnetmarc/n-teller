/*
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 */

#include "DisplayManager.h"
#include "SegmentGlyphs.h"

#include <cstdio>

DisplayManager::DisplayManager(uint8_t dataPin, uint8_t clkPin, uint8_t csPin)
    : lc(dataPin, clkPin, csPin, 1) {
}

void DisplayManager::initialize() {
    lc.shutdown(0, false);
    lc.setIntensity(0, 2);
    for (uint8_t i = 0; i < 4; i++) {
        lc.setRow(0, i, 0xFF);
    }
}

void DisplayManager::displayNumber(int16_t n, bool open) {
    if (n < 0) {
        DisplayManager::showText(" -- ");
        return;
    }

    if (n > 9999) {
        DisplayManager::showText(" HH ");
        return;
    }

    char text[8] = {};
    if (n > 999) {
        snprintf(text, sizeof(text), "%4d", n);
    } else if (n > 99) {
        snprintf(text, sizeof(text), "n%3d", n);
    } else {
        snprintf(text, sizeof(text), "n=%2d", n);
    }
    setContent(text);

    if (n > 999) {
        lc.setChar(0, 0, n / 1000, false);
    } else {
        showPattern(0, DisplayManager::getPattern('n'));
    }

    if (n > 99) {
        lc.setChar(0, 1, (n % 1000) / 100, false);
    } else {
        showPattern(1, DisplayManager::getPattern('='));
    }

    if (n > 9) {
        lc.setChar(0, 2, (n % 100) / 10, false);
    } else {
        showPattern(2, 0);
    }

    lc.setChar(0, 3, n % 10, (open == false));
}

void DisplayManager::showPattern(uint8_t digit, uint8_t pattern) {
    lc.setRow(0, digit, pattern);
}

void DisplayManager::showText(const char *text) {
    setContent(text);
    // Display up to 4 characters
    for (uint8_t i = 0; i < 4 && text[i] != '\0'; i++) {
        showPattern(i, DisplayManager::getPattern(text[i]));
    }
}

const char *DisplayManager::content() const {
    return mContent;
}

void DisplayManager::setContent(const char *text) {
    uint8_t i = 0;
    for (; i < 4 && text[i] != '\0'; ++i) {
        mContent[i] = text[i];
    }
    mContent[i] = '\0';
}

uint8_t DisplayManager::getPattern(char character) {
    const int index = static_cast<int>(character) - SEGMENT_GLYPH_FIRST_ASCII;
    if (index < 0 || index >= SEGMENT_GLYPH_COUNT) {
        return 0;
    }
    return segment_glyphs[index];
}
