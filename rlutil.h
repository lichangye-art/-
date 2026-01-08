#pragma once
/**
 * File: rlutil.h
 * Cross-platform utilities for console mode.
 */

#ifndef RLUTIL_INLINE
    #ifdef _MSC_VER
        #define RLUTIL_INLINE __inline
    #else
        #define RLUTIL_INLINE static __inline__
    #endif
#endif

#ifdef __cplusplus
    #include <iostream>
    #include <string>
    #include <cstdio>
    namespace rlutil {
        RLUTIL_INLINE void locate(int x, int y);
    }
#else
    #include <stdio.h>
    #include <string.h>
    RLUTIL_INLINE void locate(int x, int y);
#endif

#ifdef _WIN32
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #include <windows.h>
    #include <conio.h>
    #define getch _getch
    #define kbhit _kbhit
#else
    #include <termios.h>
    #include <unistd.h>
    #include <sys/ioctl.h>
    #include <sys/types.h>
    #include <sys/time.h>

RLUTIL_INLINE int getch(void) {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

RLUTIL_INLINE int kbhit(void) {
    static struct termios oldt, newt;
    int cnt = 0;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    newt.c_iflag = 0;
    newt.c_oflag = 0;
    newt.c_cc[VMIN] = 1;
    newt.c_cc[VTIME] = 1;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ioctl(0, FIONREAD, &cnt);
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 100;
    select(STDIN_FILENO+1, NULL, NULL, NULL, &tv);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return cnt;
}
#endif

#ifdef __cplusplus
namespace rlutil {
    typedef std::string RLUTIL_STRING_T;
    #define RLUTIL_PRINT(st) do { std::cout << st; } while(false)
#else
    typedef const char* RLUTIL_STRING_T;
    #define RLUTIL_PRINT(st) printf("%s", st)
#endif

enum {
    BLACK, BLUE, GREEN, CYAN, RED, MAGENTA, BROWN, GREY,
    DARKGREY, LIGHTBLUE, LIGHTGREEN, LIGHTCYAN, LIGHTRED,
    LIGHTMAGENTA, YELLOW, WHITE
};

const RLUTIL_STRING_T ANSI_CLS = "\033[2J\033[3J";
const RLUTIL_STRING_T ANSI_CURSOR_HIDE = "\033[?25l";
const RLUTIL_STRING_T ANSI_CURSOR_SHOW = "\033[?25h";
const RLUTIL_STRING_T ANSI_CURSOR_HOME = "\033[H";

RLUTIL_INLINE void setColor(int c) {
#if defined(_WIN32)
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    SetConsoleTextAttribute(hConsole, (csbi.wAttributes & 0xFFF0) | (WORD)c);
#else
    const char* colors[] = {
        "\033[22;30m", "\033[22;34m", "\033[22;32m", "\033[22;36m",
        "\033[22;31m", "\033[22;35m", "\033[22;33m", "\033[22;37m",
        "\033[01;30m", "\033[01;34m", "\033[01;32m", "\033[01;36m",
        "\033[01;31m", "\033[01;35m", "\033[01;33m", "\033[01;37m"
    };
    if (c >= 0 && c <= 15) RLUTIL_PRINT(colors[c]);
#endif
}

RLUTIL_INLINE void cls(void) {
#if defined(_WIN32)
    const HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    const COORD coordScreen = {0, 0};
    DWORD cCharsWritten;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    const DWORD dwConSize = csbi.dwSize.X * csbi.dwSize.Y;
    FillConsoleOutputCharacter(hConsole, (TCHAR)' ', dwConSize, coordScreen, &cCharsWritten);
    FillConsoleOutputAttribute(hConsole, csbi.wAttributes, dwConSize, coordScreen, &cCharsWritten);
    SetConsoleCursorPosition(hConsole, coordScreen);
#else
    RLUTIL_PRINT(ANSI_CLS);
    RLUTIL_PRINT(ANSI_CURSOR_HOME);
#endif
}

RLUTIL_INLINE void locate(int x, int y) {
#if defined(_WIN32)
    COORD coord;
    coord.X = (SHORT)(x - 1);
    coord.Y = (SHORT)(y - 1);
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
#else
    #ifdef __cplusplus
        std::cout << "\033[" << y << ";" << x << "H";
    #else
        printf("\033[%d;%df", y, x);
    #endif
#endif
}

RLUTIL_INLINE void hidecursor(void) {
#if defined(_WIN32)
    HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO structCursorInfo;
    GetConsoleCursorInfo(hConsoleOutput, &structCursorInfo);
    structCursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsoleOutput, &structCursorInfo);
#else
    RLUTIL_PRINT(ANSI_CURSOR_HIDE);
#endif
}

RLUTIL_INLINE void showcursor(void) {
#if defined(_WIN32)
    HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO structCursorInfo;
    GetConsoleCursorInfo(hConsoleOutput, &structCursorInfo);
    structCursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(hConsoleOutput, &structCursorInfo);
#else
    RLUTIL_PRINT(ANSI_CURSOR_SHOW);
#endif
}

RLUTIL_INLINE void msleep(unsigned int ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000);
#endif
}

RLUTIL_INLINE void anykey() {
    getch();
}

#ifdef __cplusplus
} // namespace rlutil
#endif