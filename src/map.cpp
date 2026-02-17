#include "../include/map.h"

Map::Map(int n) : diameter(n) {}

int Map::get_diameter() const {
	return diameter;
}

void Map::createboard(int diameter, int* board) {
	int magicpotion_Num = 1;
	int tree_Num = (diameter * diameter) / 40;
	int water_Num = (diameter * diameter) / 40;
	int earth_Num = diameter * diameter - 2 - tree_Num - water_Num;

	int rn; //randomnumber
	*(board + 0 * diameter + 0) = -1;
	*(board + 0 * diameter + (diameter - 1)) = -1;
	*(board + (diameter - 1) * diameter + 0) = -1;
	*(board + (diameter - 1) * diameter + (diameter - 1)) = -1;

	for (int i = 1; i < diameter - 1; i++) {
		*(board + i * diameter + 0) = -2;
	}

	for (int i = 1; i < diameter - 1; i++) {
		*(board + i * diameter + (diameter - 1)) = -2;
	}

	for (int i = 1; i < diameter - 1; i++) {
		*(board + 0 * diameter + i) = -3;
	}

	for (int i = 1; i < diameter - 1; i++) {
		*(board + (diameter - 1) * diameter + i) = -3;
	}

	for (int i = 1; i < diameter - 1; i++) {
		for (int j = 1; j < diameter - 1; j++) {
			do {
				rn = rand() % 100;
			} while ((rn >= 0 && rn < 3 && tree_Num == 0) || (rn >= 3 && rn < 6 && water_Num == 0) ||
				(rn >= 6 && rn < 9 && magicpotion_Num == 0) || (rn >= 9 && rn < 100 && earth_Num == 0));

			if (rn >= 0 && rn < 3 && tree_Num != 0) {
				*(board + i * diameter + j) = 2;
				tree_Num = tree_Num - 1;
			}
			if (rn >= 3 && rn < 6 && water_Num != 0) {
				*(board + i * diameter + j) = 1;
				water_Num = water_Num - 1;
			}
			if (rn >= 6 && rn < 9 && magicpotion_Num != 0) {
				*(board + i * diameter + j) = 3;
				magicpotion_Num = magicpotion_Num - 1;
			}
			if (rn >= 9 && rn < 100 && earth_Num != 0) {
				*(board + i * diameter + j) = 0;
				earth_Num = earth_Num - 1;
			}
		}
	}
}

void Map::changeboard(int diameter, int* board, const Avatar& avatar, const vector<Werewolf>& w, const vector<Vampire>& v) {
	int x, y;
	x = avatar.get_x();
	y = avatar.get_y();
	*(board + x * diameter + y) = 4;

	for (size_t i = 0; i < w.size(); ++i) {
		x = w[i].get_x();
		y = w[i].get_y();
		*(board + x * diameter + y) = 6;
	}
	for (size_t i = 0; i < v.size(); ++i) {
		x = v[i].get_x();
		y = v[i].get_y();
		*(board + x * diameter + y) = 5;
	}
}

void Map::printboard(int diameter, int* board, int a) {
	cout << "\n\n\nIt is: ";
	if (a <= 20)
		cout << "Day.\n\n";
	else
		cout << "Night.\n\n";
	for (int i = 0; i < diameter; i++) {
		cout << "\t\t\t";
		for (int j = 0; j < diameter; j++) {
			if (*(board + i * diameter + j) == 6)
				cout << FYEL("W ");
			if (*(board + i * diameter + j) == 5)
				cout << "V ";
			if (*(board + i * diameter + j) == 4)
				cout << BOLD(FRED("A "));
			if (*(board + i * diameter + j) == 3)
				cout << FCYN("P ");
			if (*(board + i * diameter + j) == 2)
				cout << FGRN("Y ");
			if (*(board + i * diameter + j) == 1)
				cout << FBLU("~ ");
			if (*(board + i * diameter + j) == 0)
				cout << FLGR("  ");
			if (*(board + i * diameter + j) == -1)
				cout << FRED("+");
			if (*(board + i * diameter + j) == -2)
				cout << FYEL("|");
			if (*(board + i * diameter + j) == -3)
				cout << FYEL("==");
		}
		cout << endl;
	}
	cout << "\n\t\t\t" << BOLD("YOU MOVE WITH W, A, S, D\n\t\t\tPRESS '0' TO TERMINATE GAME\n\t\t\tPRESS 'P' TO PAUSE GAME\n\t\t\tPRESS 'M' TO USE A MAGIC POTION");
}

void Map::move_down(const Map& nmap, Avatar& avatar, int* board) {
	int x, y;
	x = avatar.get_x();
	y = avatar.get_y();
	int diameter = nmap.get_diameter();
	if (*(board + (x + 1) * diameter + y) == -3 || *(board + (x + 1) * diameter + y) == 1 || *(board + (x + 1) * diameter + y) == 2 || *(board + (x + 1) * diameter + y) == 5 || *(board + (x + 1) * diameter + y) == 6) {
		return;
	}
	if (*(board + (x + 1) * diameter + y) == 3) {
		avatar.increase_magicpot_num();
	}
	*(board + x * diameter + y) = 0;
	x += 1;
	avatar.set_x(x);
	*(board + x * diameter + y) = 4;
}

void Map::move_up(const Map& nmap, Avatar& avatar, int* board) {
	int x, y;
	x = avatar.get_x();
	y = avatar.get_y();
	int diameter = nmap.get_diameter();
	if (*(board + (x - 1) * diameter + y) == -3 || *(board + (x - 1) * diameter + y) == 1 || *(board + (x - 1) * diameter + y) == 2 || *(board + (x - 1) * diameter + y) == 5 || *(board + (x - 1) * diameter + y) == 6) {
		return;
	}
	if (*(board + (x - 1) * diameter + y) == 3) {
		avatar.increase_magicpot_num();
	}
	*(board + x * diameter + y) = 0;
	x -= 1;
	avatar.set_x(x);
	*(board + x * diameter + y) = 4;
}

void Map::move_left(const Map& nmap, Avatar& avatar, int* board) {
	int x, y;
	x = avatar.get_x();
	y = avatar.get_y();
	int diameter = nmap.get_diameter();
	if (*(board + x * diameter + y - 1) == -2 || *(board + x * diameter + y - 1) == 1 || *(board + x * diameter + y - 1) == 2 || *(board + x * diameter + y - 1) == 5 || *(board + x * diameter + y - 1) == 6) {
		return;
	}
	if (*(board + x * diameter + y - 1) == 3) {
		avatar.increase_magicpot_num();
	}
	*(board + x * diameter + y) = 0;
	y -= 1;
	avatar.set_y(y);
	*(board + x * diameter + y) = 4;
}

void Map::move_right(const Map& nmap, Avatar& avatar, int* board) {
	int x, y;
	x = avatar.get_x();
	y = avatar.get_y();
	int diameter = nmap.get_diameter();
	if (*(board + x * diameter + y + 1) == -2 || *(board + x * diameter + y + 1) == 1 || *(board + x * diameter + y + 1) == 2 || *(board + x * diameter + y + 1) == 5 || *(board + x * diameter + y + 1) == 6) {
		return;
	}
	if (*(board + x * diameter + y + 1) == 3) {
		avatar.increase_magicpot_num();
	}
	*(board + x * diameter + y) = 0;
	y += 1;
	avatar.set_y(y);
	*(board + x * diameter + y) = 4;
}
