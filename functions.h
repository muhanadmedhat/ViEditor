#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "keyboard.h"
#include "screen.h"
#include <string>
#include <vector>

// --- High-Level Application Logic Declarations ---

void drawMenu(const std::vector<std::string> &items, int selectedItem);
void showMainMenu();
void newEditorDocument(int size);
void insertCharacter(char c, char* document, int &currPos, int &currLength, int maxSize);
void deleteCharacter( char* document, int &currPos, int &currLength, int maxSize);
void saveToFile(std::string name , char* document);
void displayFile(std::string);

#endif // FUNCTIONS_H