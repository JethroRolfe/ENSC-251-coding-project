/*
 * UserInterfaceElements.cpp
 *
 * Created on: Nov 9, 2026
 * Author: Darcy
 */

//	Use C++ raw string literals: R"(...)" with a custom delimiter so the characters in the art itself don't terminate the string. Note tab indentations and another other
//  character used between the parentheses ( ... ) will be included as game artwork.
//
// Keep artwork flush to the left and use appropriate spaces to create a dimensional box around the artwork. Don't use tabs.
// I.e., with the first line of the artwork in-line with the opening parentheses and the closing parentheses vertically aligned to the widest line.

#include "UserInterfaceElements.h"
#include <vector> // for menus
#include <algorithm> // for std::max moveCursor
#include <iostream>
#include <windows.h> // Windows API for accessing operating system resources safely.
// We use handles, such as the HANDLE or HWND data types to create variables that will be passed into the Windows API member functions for reading or modifying the terminal window.
// Think of handles like pointers with additional layers of abstraction.


const char* UserInterfaceElements::title = R"ART( /$$$$$$$            /$$                    /$$$$$$$$        /$$    
| $$__  $$          | $$                   |__  $$__/       | $$    
| $$  \ $$ /$$$$$$ /$$$$$$      /$$$$$$       | $$ /$$$$$$ /$$$$$$  
| $$$$$$$/|____  $|_  $$_/$$$$$|____  $$/$$$$$| $$|____  $|_  $$_/  
| $$__  $$ /$$$$$$$ | $$|______//$$$$$$|______| $$ /$$$$$$$ | $$    
| $$  \ $$/$$__  $$ | $$ /$$   /$$__  $$      | $$/$$__  $$ | $$ /$$
| $$  | $|  $$$$$$$ |  $$$$/  |  $$$$$$$      | $|  $$$$$$$ |  $$$$/
|__/  |__/\_______/  \___/     \_______/      |__/\_______/  \___/  
  /$$$$$$            /$$                                            
 /$$__  $$          | $$                                            
| $$  \__/ /$$$$$$ /$$$$$$                                          
| $$      |____  $|_  $$_/                                          
| $$       /$$$$$$$ | $$                                            
| $$    $$/$$__  $$ | $$ /$$                                        
|  $$$$$$|  $$$$$$$ |  $$$$/                                        
 \______/ \_______/  \___/                                           )ART";


// Size: 45 x 15
const char* UserInterfaceElements::botL = R"ART(      +---+                                  
      |###|                                  
      |###|                                  
      |###|                                  
      |###|                                  
      |###|                                  
      |###|                                  
 wumvw|###|mwvumvwumvwumvwumvwumvwumvw,      
  "(__)##(___)(__),   _/(_)/     ,(_)(_)     
  /(_)|###|(___)(_)  (__)(__)___/(_)(__)\    
 (_)(_)###(_)(____)  ._(__)(_______)(___)    
 '(__)|###|(__)(_)\,.(___)(_)/'  (_)(__)_.   
  (___)###|(___)(__)(__)(__)/    "(_)(____), 
  '""/#####\""'  " `" ""'"         "'  "'""  
     "''""''                                 )ART";

// Size: 45 x 15
const char* UserInterfaceElements::botR = R"ART(                                 +---+     
                                 |###|      
                                 |###|      
                                 |###|      
                                 |###|      
                                 |###|      
                                 |###|      
    muwvmuwvmuwvmuwvmuwvmuwvmuvwm|###|vw    
   ,__(_)(__)(_)(_)/""`""""`""`(_)###|\__   
 ,_/(__)(__)(_)(__), ()-()  ,_/(_)###|(_)   
.(_)(__)(____)(_)(_)  \"/  .(__)(_)#(__)\_  
`(__)(___)(_)(_)(_)\___`   `(_ _)|###|(__)\ 
 /(_)(_)(__)(__)(___)(_).,/(_)(_)|#(_)(___).
 ``  ""`"" ""`"  ``""`"" ``" ``"/#####\`""` 
                                "`""`""      )ART";
// Size: 45 x 4
const char* UserInterfaceElements::botM = R"ART( _______________._____.,____________,___.
`(__)(___)(_)(_)(___)(_)(__)(_)(_)(__)(_)\_
/(_)(_)(__)(__)(_)(___)(_)(___)(__)(___)(__),
``  ""`""`  `"  `"``"" `"`"  ``""`"  ``""`"" )ART";

void UserInterfaceElements::printArtAt(const char* art, int startRow, int startCol) {
    int row = 0;
    const char* line = art;

    while (*line != '\0') {
        const char* end = line;
        while (*end != '\0' && *end != '\n') {
            ++end;
        }

        int len = static_cast<int>(end - line);
        if (len > 0) {
            std::cout << "\033[" << (startRow + row) << ";" << startCol << "H";
            std::cout.write(line, len);
        }

        ++row;
        line = (*end == '\n') ? (end + 1) : end;
    }
}

void UserInterfaceElements::drawBottomCorners() {
    updateDimensions();

    constexpr int artHeight = 15;
    constexpr int botRWidth = 44;

    int startRow = windowRows - artHeight + 1;
    int botRCol = windowCols - botRWidth + 1;

    printArtAt(botL, startRow, 1);
    printArtAt(botR, startRow, botRCol);
    std::cout << std::flush;
}


UserInterfaceElements::UserInterfaceElements() {
    windowCols = 0;
    windowRows = 0;
    cursorCol = 1;
	cursorRow = 1;

    enableConsoleFormatting();
    maximizeConsoleWindow();
    updateDimensions(); // if console resizing takes too long, this may not properly update in time. Add sleep(50) if this happens.

}

// Reads a single key press without waiting for Enter.
// Returns virtual key code (e.g., VK_UP, VK_DOWN, VK_RETURN) or the (positive) ASCII character code.
// Ignores key-release events (bKeyDown == FALSE) so each press triggers once.
// Filter out non-key events (MOUSE_EVENT, WINDOW_BUFFER_SIZE_EVENT).
int UserInterfaceElements::readKeyPress() const {
    HANDLE inputHandle = GetStdHandle(STD_INPUT_HANDLE);
    INPUT_RECORD record; // reads the last console event (like mouse movement, window resizing or keyboard input)
    DWORD eventsRead = 0; // running total of console events

    while (true) {
    	// ReadConsoleInputA will wait until a single event is read.
    	// We want a TRUE return if the handle is valid, a record is read, we have at least 1 record to read and update what events we read (typically the 1 event)
        if (ReadConsoleInputA(inputHandle, &record, 1, &eventsRead)) {
        	// filter events to only be key pressed down (bkeyDown) while ignoring holding or releasing a key and that its a matching key
			if (record.EventType == KEY_EVENT && record.Event.KeyEvent.bKeyDown) {
				const KEY_EVENT_RECORD& key = record.Event.KeyEvent; // record the key event
		        // arrow keys do not have a standard ASCII character code, so we use virtual keys to match and return it
				if (key.wVirtualKeyCode == VK_UP || key.wVirtualKeyCode == VK_DOWN || key.wVirtualKeyCode == VK_RETURN) {
					return static_cast<int>(key.wVirtualKeyCode); //
				}
				// check that the key pressed has a valid ASCII code
				if (key.uChar.AsciiChar != 0) {
					return static_cast<unsigned char>(key.uChar.AsciiChar); // cast it to an unsigned char to avoid return a negative number
				}
			}
    	}
    }
}

// Displays menu options starting at (startCol, startRow) and returns the 0-based
// index selected by the user. Supports Up/Down arrows + Enter, or number keys '1'-'9'.
int UserInterfaceElements::selectMenuOption(const std::vector<std::string>& options, int startCol, int startRow) {
    if (options.empty()) {
        return -1;
    }

    setCursorVisibility(false);

    int selectedIndex = 0;
    const int count = static_cast<int>(options.size());

    while (true) {
        for (int i = 0; i < count; ++i) {
            moveCursor(startCol, startRow + i);
            if (i == selectedIndex) {
                std::cout << "> [" << (i + 1) << "] " << options[i] << "  ";
            } else {
                std::cout << "  [" << (i + 1) << "] " << options[i] << "  ";
            }
        }
        std::cout << std::flush;

        int key = readKeyPress();

        if (key == VK_RETURN) {
            return selectedIndex;
        }

        // back-up in case arrow keys are not recognized
        if (key >= '1' && key <= '9') {
            int chosen = key - '1'; // 0-based
            // check that the input maps to the number of options
            if (chosen < count) {
                return chosen;
            }
        }
        // up and down is +1 or -1, respectfully. Uses mod to wrap user input to first or last menu option
        if (key == VK_UP) {
            selectedIndex = (selectedIndex - 1 + count) % count;
        } else if (key == VK_DOWN) {
            selectedIndex = (selectedIndex + 1) % count;
        }
    }
}

void UserInterfaceElements::clearArea(int startCol, int startRow, int leg, int wid) {
    if (leg <= 0 || wid <= 0) {
        return;
    }

    const std::string blanks(static_cast<std::size_t>(wid), ' ');

    for (int r = 0; r < leg; ++r) {
        moveCursor(startCol, startRow + r);
        std::cout << blanks;
    }
    std::cout << std::flush;
}

void UserInterfaceElements::updateDimensions() {
	HANDLE outputHandle = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO bufferInfo; // CONSOLE_SCREEN_BUFFER_INFO is a struct defined by <windows.h> that Windows fills with details about the console buffer and visible window

	// Queries Windows for the console's current state and populates bufferInfo. It returns a non-zero value on success, which is why it sits inside an if check
	if (GetConsoleScreenBufferInfo(outputHandle, &bufferInfo)) {
		// static_cast<int> instead of returning SHORT. Add +1 to map columns and rows from 1 to n (instead of default 0 to n-1).
		// We use srWindow to specify we want to know only the buffer size of the current visible window. We subtract these values to handle scroll-bar movement as this changes the origin.
		windowCols = static_cast<int>(bufferInfo.srWindow.Right - bufferInfo.srWindow.Left + 1);
		windowRows = static_cast<int>(bufferInfo.srWindow.Bottom - bufferInfo.srWindow.Top + 1);
	}
}

// Reads current cursor visibility via Win32 API and toggles it on or off.
// Potential issues:
// - Remember to leave the cursor visible before exiting your program so the
//   command prompt keeps its normal cursor.
void UserInterfaceElements::toggleCursorVisibility() {
    HANDLE outputHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;

    // Populate cursorInfo with Windows' current cursor settings (like position and blinking line)
    if (!GetConsoleCursorInfo(outputHandle, &cursorInfo)) {
        return; // exit if API call fails, dont assign
    }

    cursorInfo.bVisible = (cursorInfo.bVisible == FALSE) ? TRUE : FALSE; // read the setting (.bVisible) for a blinking line and invert it
    SetConsoleCursorInfo(outputHandle, &cursorInfo); // update the console with our inverted setting
}

void UserInterfaceElements::setCursorVisibility(bool visible) {
    if (visible) {
        std::cout << "\033[?25h" << std::flush;
    } else {
        std::cout << "\033[?25l" << std::flush;
    }
}

void UserInterfaceElements::maximizeConsoleWindow() {
    HWND consoleWindow = GetConsoleWindow();
      if (consoleWindow) {
          ShowWindow(consoleWindow, SW_MAXIMIZE);
      }
}

void UserInterfaceElements::enableConsoleFormatting() {
    HANDLE outputHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD consoleMode = 0;

    // Enables ANSI escape sequences (such as \033[row;colH for cursor positioning)
    if (outputHandle != INVALID_HANDLE_VALUE && GetConsoleMode(outputHandle, &consoleMode)) {
    	consoleMode = consoleMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING; // bitwise OR adds to the flag without writing over the existing flag's bitmask
        SetConsoleMode(outputHandle, consoleMode);
    }
}


// Moves cursor to 1-based (col, row) and stores the position in member variables.
// Potential issues:
// - Only tracks moves made through this method; printing text advances the terminal's
//   real cursor to the right without updating cursorCol.
// - Clamps col and row to at least 1 so ANSI codes never receive zero or negative numbers.
void UserInterfaceElements::moveCursor(int col, int row) {
    cursorCol = std::max(1, col);
    cursorRow = std::max(1, row);

    std::cout << "\033[" << cursorRow << ";" << cursorCol << "H" << std::flush;
}

// Clears the visible console screen and moves the cursor back to (1, 1).
// Potential issues:
// - Assumes enableConsoleFormatting() enabled ENABLE_VIRTUAL_TERMINAL_PROCESSING;
//   otherwise "\033[2J" prints literally instead of clearing.
// - Clears the visible display area, not necessarily thousands of historical
//   scrollback lines above the window.
void UserInterfaceElements::clearScreen() {
    std::cout << "\033[2J" << std::flush;
    moveCursor(1, 1);
}

int UserInterfaceElements::getWindowCols() const {
    return windowCols;
}

int UserInterfaceElements::getWindowRows() const {
    return windowRows;
}

int UserInterfaceElements::getCursorCol() const {
    return cursorCol;
}

int UserInterfaceElements::getCursorRow() const {
    return cursorRow;
}








