/*
 * UserInterfaceElements.h
 *
 *  Created on: Nov 9, 2026
 *      Author: Darcy
 */

#ifndef USERINTERFACEELEMENTS_H_
#define USERINTERFACEELEMENTS_H_

#include <string>
#include <vector>


class UserInterfaceElements {
private:
    int windowCols;
    int windowRows;
    int cursorCol;
	int cursorRow;

public:
	// ASCII artwork, using static literals and pointers is more lightweight than std::string.
	static const char* title;;
	static const char* round;
	static const char* botL;
	static const char* botR;
	static const char* botM;

	int selectMenuOption(const std::vector<std::string>& options, int startCol, int startRow);
	int readKeyPress() const;

    UserInterfaceElements();
    // start-up and update
    void updateDimensions();
    void maximizeConsoleWindow();
    void clearScreen();
    void moveCursor(int col, int row);
    void setCursorVisibility(bool visible);
    void toggleCursorVisibility();
    // methods for drawing to console window
    void clearArea(int startCol, int startRow, int leg, int wid);
    void enableConsoleFormatting();
    void printArtAt(const char* art, int startRow, int startCol);
    void drawBottomCorners();
    // getter functions
    int getWindowCols() const;
    int getWindowRows() const;
    int getCursorCol() const;
	int getCursorRow() const;
};
#endif /* USERINTERFACEELEMENTS_H_ */
