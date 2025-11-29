#include <iostream>
#include "functions.h"
using namespace std;
// The main entry point for the application.
// All logic is handled by the functions declared in draw.h.
int main()
{
    showCursor(false); // Hide the cursor for a clean UI

    showMainMenu(); // Run the application's main logic

    //showCursor(true); // Show the cursor again before the program closes

    return 0;
}