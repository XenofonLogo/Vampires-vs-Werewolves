#include "../include/game_io.h"

#include <chrono>
#include <cctype>
#include <iostream>
#include <string>
#include <thread>

using namespace std;

void clear_screen() {
	cout << "\033[2J\033[H";
}

void sleep_ms(int milliseconds) {
	this_thread::sleep_for(chrono::milliseconds(milliseconds));
}

void wait_for_enter() {
	cout << "\nPress Enter to continue...";
	string tmp;
	getline(cin >> ws, tmp);
}

char get_action() {
	cout << "\nAction [W/A/S/D, M=magic potion, P=pause, 0=exit]: ";
	string input;
	getline(cin, input);
	if (input == " ") {
		return 'M';
	}
	if (input.empty()) {
		return '\0';
	}
	if ((input.size() == 5) &&
		toupper(static_cast<unsigned char>(input[0])) == 'S' &&
		toupper(static_cast<unsigned char>(input[1])) == 'P' &&
		toupper(static_cast<unsigned char>(input[2])) == 'A' &&
		toupper(static_cast<unsigned char>(input[3])) == 'C' &&
		toupper(static_cast<unsigned char>(input[4])) == 'E') {
		return 'M';
	}
	return static_cast<char>(toupper(static_cast<unsigned char>(input[0])));
}