#include "functions.h"
#include <iostream>
#include <vector>
#include <string>
#include <fstream>  

#ifdef _WIN32
#include <windows.h> // For Windows API
#include <conio.h>   // For _getch()
#else
#include <unistd.h>  // For POSIX systems
#include <termios.h> // For terminal settings
#endif
using namespace std;

// --- High-Level Logic Implementation ---

void insertCharacter(char c, char* document, int &currPos, int &currLength, int maxSize)
{
    // Shift characters to the right from currPos to insert character between the document
    for (int i = currLength; i > currPos; --i)
    {
        document[i] = document[i - 1];
    }
    // Insert the new character
    document[currPos] = c;
    currPos++;
    currLength++;
    // Null-terminate the string
    document[currLength] = '\0';

    // Redraw the document on screen
    clearScreen();
    gotoxy(0, 0);
    std::cout << document;
    gotoxy(currPos, 0); // Move cursor to the current position

}


void deleteCharacter( char* document, int &currPos, int &currLength, int maxSize){
    
    for(int i=currPos ; i<currLength ;i++){
        document[i] = document[i+1];
    }
    currLength--;
    document[currLength]='\0';
    
    clearScreen();
    gotoxy(0, 0);
    std::cout << document;
    gotoxy(currPos, 0);
}

void saveToFile(string name, char* document){
    // Open file for writing
        ofstream outFile(name);
        
        if(outFile.is_open()){
            // Write the document content to file
            outFile << document;
            outFile.close();
            gotoxy(10, 14);
            cout << "Document saved successfully to " << name << "!" << endl;

        }
        else{
            gotoxy(10, 14);
            cout << "Error: Could not save file!" << endl;
            
        }
}

void newEditorDocument(int size)
{
    clearScreen();
    showCursor(true);
    char *document = (char *)malloc(size * sizeof(char));
    int currPos = 0;
    int currLength = 0;
    // Initial display
    document[0] = '\0';
    gotoxy(0, 0);
    cout << document;
    gotoxy(currPos, 0);
    bool isEditing = true;

    while(isEditing){
    gotoxy(0, 0);
    std::cout << document;
    gotoxy(currPos, 0);
    int key =readKey();
    if (key == 27)
{
    int next = readKey();
    if (next == '[')
    {
        key = readKey();
        switch (key)
        {
        case KEY_UP:
        case KEY_LEFT:
            if(currPos > 0)
                currPos--;
            break;
        case KEY_DOWN:
        case KEY_RIGHT:
            if(currPos < currLength)
                currPos++;
            break;
        }
    }
    else
    {
        // ESC was pressed alone (not an escape sequence)
        clearScreen();
        gotoxy(10, 10);
        cout << "Do you want to save the document? [Y/N]: ";
        showCursor(true);
        
        char button;
        cin >> button;
        
        
        while(button != 'Y' && button != 'y' && button != 'N' && button != 'n'){
            cout << "Please enter Y or N only: ";
            cin >> button;
        }
        
        if(button == 'Y' || button == 'y'){
        // Save the document
        gotoxy(10, 12);
        cout << "Enter filename to save: ";
        
        string filename;
        cin >> filename; 
        
        saveToFile(filename , document);       
    }
    isEditing = false;
    }
}else{
            if(key == KEY_BACKSPACE || key == KEY_DELETE){
                if(currPos == 0){  
                    gotoxy(10,10);
                    std::cout << "There are no elements!";
                }else{  //  delete when position is NOT 0
                     currPos--;  // Move cursor back first
                     deleteCharacter(document, currPos, currLength, size);
                }
            }else if(key >=32 && key <=126){ // Printable characters
                if(currLength < size){
                insertCharacter((char)key, document, currPos, currLength, size);
            }else{
                gotoxy(10,10);
                std::cout << "Document size limit reached!";
                }
            }
        }
    }
    free(document); 
    return;   
}

void displayFile(string name){
        clearScreen();
        ifstream infile(name);

        if(infile.is_open()){
            char ch;
            while(infile.get(ch)) {
            cout << ch;
            }
        infile.close();

        }else{
            gotoxy(10, 14);
            cout << "There is no file with that name" << endl;
        }
        return;
}


void drawMenu(const std::vector<std::string> &items, int selectedItem)
{
    int startY = 5;
    int startX = 25;

    for (int i = 0; i < items.size(); ++i)
    {
        gotoxy(startX, startY + i * 2);

        if (i == selectedItem)
        {
            setColor(15);
            std::cout << ">> " << items[i] << " <<";
        }
        else
        {
            setColor(9);
            std::cout << "   " << items[i] << "   ";
        }
    }
    gotoxy(0, startY + items.size() * 2 + 2);
    setColor(15);
}

void showMainMenu()
{
    std::vector<std::string> menuItems = {"New", "Display", "Exit"};
    int currentSelection = 0;
    int key = 0;
    bool isRunning = true;

    while (true)
    {
        clearScreen();
        drawMenu(menuItems, currentSelection);

        key = readKey();

#ifdef _WIN32
        if (key == 224 || key == 0)
        {
            key = readKey();
            switch (key)
            {
            case KEY_UP:
            case KEY_LEFT:
                currentSelection = (currentSelection == 0) ? menuItems.size() - 1 : currentSelection - 1;
                break;
            case KEY_DOWN:
            case KEY_RIGHT:
                currentSelection = (currentSelection == menuItems.size() - 1) ? 0 : currentSelection + 1;
                break;
            case KEY_HOME:
                currentSelection = 0;
                break;
            case KEY_END:
                currentSelection = menuItems.size() - 1;
                break;
            }
        }
#else
        if (key == 27)
        {
            if (readKey() == '[')
            {
                key = readKey();
                switch (key)
                {
                case KEY_UP:
                case KEY_LEFT:
                    currentSelection = (currentSelection == 0) ? menuItems.size() - 1 : currentSelection - 1;
                    break;
                case KEY_DOWN:
                case KEY_RIGHT:
                    currentSelection = (currentSelection == menuItems.size() - 1) ? 0 : currentSelection + 1;
                    break;
                case KEY_HOME:
                case '1':
                    currentSelection = 0;
                    if (key == '1')
                        readKey();
                    break;
                case KEY_END:
                case '4':
                    currentSelection = menuItems.size() - 1;
                    if (key == '4')
                        readKey();
                    break;
                }
            }
        }
#endif

        if (key == KEY_ENTER || key == 10)
        {
            if (currentSelection == 0)
            {
                clearScreen();
                gotoxy(10, 5);
                int size = 0;
                showCursor(true);
                /*while(size <= 0) {
                    clearScreen();
                    gotoxy(10, 5);
                    cout << "Enter the size of the new document (must be > 0): ";
                    cin >> size;
                    
                    if(cin.fail()) {
                        cin.clear();              // Clear the error flag
                        cin.ignore(10000, '\n');  // Discard invalid input from buffer
                        size = 0;                 // Set size to invalid value to continue loop
                    }
                }*/
               bool validInput = false;
               while(!validInput) {
                gotoxy(10, 9);
                std::cout << "                                                                                                            "; // Clear the line
                gotoxy(10, 9);
                setColor(9);
                
                std::cout << "Enter the size of the new document (must be > 0): ";
                setColor(15);
                string input;
                getline(cin, input);

                if(input == ""){
                    input = "0";
                }
                
                
                validInput = true;
                for(char c : input) {
                    if(!isdigit(c)) {
                        validInput = false;
                        break;
                    }
                }

                if(validInput) {
                    size = stoi(input);
                    if(size <= 0) {
                        validInput = false;
                    }
                }
            
                }

               
                newEditorDocument(size);
                gotoxy(10, 7);
                std::cout << "(Press Backspace, Home, or End to return)";
                handlePageInput();
            }
            else if (currentSelection == 1)
            {
                clearScreen();
                gotoxy(10, 5);
                std::cout << "Enter the name of the file to display: ";
                string filename;
                cin >> filename;
                displayFile(filename);
                gotoxy(10, 7);
                std::cout << "(Press Backspace, Home, or End to return)";
                handlePageInput();
            }
            else if (currentSelection == 2)
            {
                isRunning = false;
                return;
            }
        }
    }
}