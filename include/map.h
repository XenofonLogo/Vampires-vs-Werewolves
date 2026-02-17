#pragma once

#include <iostream>
#include <vector>

#include "entities.h"
#include "../colors.h"

using namespace std;

class Map {
private:
	int diameter;

public:
	Map(int n);
	int get_diameter() const;

	void createboard(int diameter, std::vector<int>& board);
	void changeboard(int diameter, std::vector<int>& board, const Avatar& avatar, const vector<Werewolf>& w, const vector<Vampire>& v);
	void printboard(int diameter, const std::vector<int>& board, int a);
	void move_down(const Map& nmap, Avatar& avatar, std::vector<int>& board);
	void move_up(const Map& nmap, Avatar& avatar, std::vector<int>& board);
	void move_left(const Map& nmap, Avatar& avatar, std::vector<int>& board);
	void move_right(const Map& nmap, Avatar& avatar, std::vector<int>& board);
};