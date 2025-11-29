#include "keyboard.h"
#ifdef _WIN32
#include <windows.h> // For Windows API
#include <conio.h>   // For _getch()
#else
#include <unistd.h>  // For POSIX systems
#include <termios.h> // For terminal settings
#endif
#include <cstdio>
using namespace std;

int readKey()
{
#ifdef _WIN32
    return _getch();
#else
    int ch;
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}

// --- Implementation of the sub-page input handler ---
void handlePageInput()
{
    while (true)
    {
        int key = readKey();

        // --- FIX IS HERE: Check for Backspace OR Delete key ---
        // This makes it work on all Linux terminals.
        if (key == KEY_BACKSPACE || key == KEY_DELETE)
        {
            return;
        }

#ifdef _WIN32
        if (key == 224 || key == 0)
        {
            key = readKey();
            if (key == KEY_HOME || key == KEY_END)
            {
                return;
            }
        }
#else
        if (key == 27)
        {
            if (readKey() == '[')
            {
                key = readKey();
                if (key == KEY_HOME || key == KEY_END || key == '1' || key == '4')
                {
                    if (key == '1' || key == '4')
                        readKey();
                    return;
                }
            }
        }
#endif
    }
}