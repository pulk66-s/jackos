#pragma once

class ITerminalGraphic {
    virtual void putc(char c) = 0;
    // virtual void putc(char c, int x, int y) = 0;
    // virtual void putc(char c, int x, int y, int color) = 0;
    // virtual void putc(char c, int x, int y, int color, int bg) = 0;

    // virtual void puts(const char* str) = 0;
    // virtual void puts(const char* str, int x, int y) = 0;
    // virtual void puts(const char* str, int x, int y, int color) = 0;
    // virtual void puts(const char* str, int x, int y, int color, int bg) = 0;
};