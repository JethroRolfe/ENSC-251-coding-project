//============================================================================
// Name        : ENSC251_Project_UI.cpp
// Author      : Darcy Gordon
// Version     : use /C "start /WAIT C:\Users\Darcy\eclipse-workspace_ENSC251\ENSC251_Project_UI\Debug\ENSC251_Project_UI.exe" to close terminal after program terminates.
// 				 May need to run configuration settings once from the menu to allow terminal to show after restart.
// Copyright   : 
// Description : Stylized UI for Windows' Command Prompt
//============================================================================

#include <iostream>
#include <algorithm>
#include <windows.h> // to handle terminal window behaviour
#include <string>
#include <vector>

using namespace std;

#include "UserInterfaceElements.h"



int main() {
	UserInterfaceElements ui;
	ui.setCursorVisibility(false);
	// Print title and await "Enter" to start
	std::cout << ui.title << std::flush;

	// Initialize all game menus
	std::vector<std::string> mainMenu = {
		"Start New Game", // 0
		"Rules", // 1
		"Quit" // 2
	};

	std::vector<std::string> settingsMenu = {
		"Change number of players (default is 2)", // 0
		"Add Bots (default is 0)", // 1
		"Continue", // 2
		"Back" // 3
	};

	std::vector<std::string> numberMenu {
		"", // 0
		"", // 1
		"", // 2
		"", // 3
		"", // 4
		"" // 5
	};

	std::vector<std::string> botsMenu = {
		"Yes", // 0
		"No", // 1
	};

	std::vector<std::string> gameTypeMenu = {
		"Minimum game (no power cards, 42 card deck)", // 0
		"Full game (Jack = Peek, Queen = Swap, King = Draw 2)", // 1
	};





	while(true) {

		int choice = ui.selectMenuOption(mainMenu, 35, 12);
		ui.clearArea(35,12,3,36);


		// Set-up player list if choice is "Start New Game"
		if (choice == 0) {
			// Decide on game
			ui.moveCursor(35,11);
			std::cout << "Which game do you want to play?" << std::flush;
			int gameType = ui.selectMenuOption(gameTypeMenu, 35, 12);
			ui.clearArea(35,12,3,60);


			// Grab player count
			ui.moveCursor(35,11);
			std::cout << "Select number of players:" << std::flush;
			int playerCount = ui.selectMenuOption(numberMenu, 35, 12);
			ui.clearArea(35,12,7,36);

			// Grab each player's name
//			ui.selectMenuOption(settingsMenu, 35, 12);
//			int player = ui.selectMenuOption(mainMenu, 35, 12);
//			ui.clearArea(35,12,3,36);

			// Ask if they want to play with bots, clamp the input based upon available spots left
			int botCount = 0;
			if (playerCount < 6) {
				ui.moveCursor(35,11);
				std::cout << "Would you like to play with Bots?" << std::flush;

				// If yes, find how many bots to add
				if(ui.selectMenuOption(botsMenu, 35, 12) == 0) {
					ui.clearArea(35,11,7,50);
					ui.moveCursor(35,11);
					std::cout << "How many Bots would you like to play with?" << std::flush;

					// trim the menu down to the maximum addition of bots possible
					int maxBots = 6 - playerCount;
					while (maxBots > 0 && !numberMenu.empty()) {
						numberMenu.pop_back();
						--maxBots;
					}
					botCount = ui.selectMenuOption(numberMenu, 35, 12);

				} // botsMenu
			} // botCount
		} // Start game choice

		// print rules if choice is "Rules"
		if (choice == 1) {
			ui.clearScreen();
			std::cout << "Selected option index: " << choice << std::flush;
			break;
		}

		// exit if choice is "Quit"
		if (choice == 2) {
			ui.clearScreen();
			std::cout << "Selected option index: " << choice << std::flush;
			break;
		}
	} // while

	ui.setCursorVisibility(true);
	return 0;
} // main





