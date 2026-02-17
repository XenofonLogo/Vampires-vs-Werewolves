#include "../include/entities.h"

int Competitors::get_x() const {
	return x;
}

int Competitors::get_y() const {
	return y;
}

int Competitors::get_health() const {
	return health;
}

int Competitors::get_attack() const {
	return attack;
}

int Competitors::get_defense() const {
	return defense;
}

int Competitors::get_health_potion() const {
	return health_potion;
}

void Competitors::set_x(int n) {
	x = n;
}

void Competitors::set_y(int n) {
	y = n;
}

void Competitors::set_health(int n) {
	health = n;
}

void Competitors::set_attack(int n) {
	attack = n;
}

void Competitors::set_defense(int n) {
	defense = n;
}

void Competitors::set_health_potion(int n) {
	health_potion = n;
}

void Competitors::move(Competitors&, int*, int, vector<Werewolf>&, vector<Vampire>&) {
}

void Competitors::heal(Competitors& c1, Competitors& c2) {
	int hp = c1.get_health_potion();
	int h = c2.get_health();

	if (hp > 0 && h < 5 && rand() % 3 == 1) {
		h++;
		c2.set_health(h);
		hp--;
		c1.set_health_potion(hp);
	}
}

void Avatar::set_x(int n) {
	x = n;
}

void Avatar::set_y(int n) {
	y = n;
}

int Avatar::get_x() const {
	return x;
}

int Avatar::get_y() const {
	return y;
}

void Avatar::set_username(string str) {
	username = str;
}

void Avatar::set_team(int a) {
	team = a;
}

void Avatar::increase_magicpot_num() {
	magic_potion += 1;
}

void Avatar::diminish_magicpot_num() {
	magic_potion -= 1;
}

string Avatar::get_username()const {
	return username;
}

int Avatar::get_team()const {
	return team;
}

int Avatar::get_magic_potion()const {
	return magic_potion;
}

Werewolf::Werewolf() {
	Competitors::set_health(5);
	Competitors::set_attack((rand() % 2) + 2);
	Competitors::set_defense((rand() % 2));
	Competitors::set_health_potion(rand() % 3);
}

void Werewolf::move(Competitors& c, int* board, int diameter, vector<Werewolf>& w, vector<Vampire>& /*v*/) {
	int x, y;
	x = c.get_x();
	y = c.get_y();;
	int rn = rand() % 5;

	if (*(board + (x + 1) * diameter + y) == 6) {  //If friend is below ...
		Competitors* tempw = locate_w(x + 1, y, w);
		c.heal(c, *tempw);
	}
	if (*(board + x * diameter + y + 1) == 6) {   //If friend is right ...
		Competitors* tempw = locate_w(x, y + 1, w);
		c.heal(c, *tempw);
	}
	if (*(board + x * diameter + y - 1) == 6) {  //If friend is left ...
		Competitors* tempw = locate_w(x, y - 1, w);
		c.heal(c, *tempw);
	}
	if (*(board + (x - 1) * diameter + y) == 6) {   //If friend is above ...
		Competitors* tempw = locate_w(x - 1, y, w);
		c.heal(c, *tempw);
	}
	switch (rn) {
	case 0:   //move down
		if (*(board + (x + 1) * diameter + y) == 3 || *(board + (x + 1) * diameter + y) == 4 || *(board + (x + 1) * diameter + y) == -3 || *(board + (x + 1) * diameter + y) == -2 || *(board + (x + 1) * diameter + y) == 1 || *(board + (x + 1) * diameter + y) == 2) {
			return;
		}
		if (*(board + (x + 1) * diameter + y) == 5) {
			return;
		}
		if (*(board + (x + 1) * diameter + y) == 6) {
			return;
		}
		*(board + x * diameter + y) = 0;
		x += 1;
		c.set_x(x);
		*(board + x * diameter + y) = 6;
		break;
	case 1:   // move up
		if (*(board + (x - 1) * diameter + y) == 3 || *(board + (x - 1) * diameter + y) == 4 || *(board + (x - 1) * diameter + y) == -3 || *(board + (x - 1) * diameter + y) == -2 || *(board + (x - 1) * diameter + y) == 1 || *(board + (x - 1) * diameter + y) == 2) {
			return;
		}
		if (*(board + (x - 1) * diameter + y) == 5) {
			return;;
		}
		if (*(board + (x - 1) * diameter + y) == 6) {
			return;;
		}
		*(board + x * diameter + y) = 0;
		x -= 1;
		c.set_x(x);
		*(board + x * diameter + y) = 6;
		break;
	case 2:  //move right
		if (*(board + x * diameter + y + 1) == 3 || *(board + x * diameter + y + 1) == 4 || *(board + x * diameter + y + 1) == -3 || *(board + x * diameter + y + 1) == -2 || *(board + x * diameter + y + 1) == 1 || *(board + x * diameter + y + 1) == 2) {
			return;
		}
		if (*(board + x * diameter + y + 1) == 5) {
			return;
		}
		if (*(board + x * diameter + y + 1) == 6) {
			return;
		}
		*(board + x * diameter + y) = 0;
		y += 1;
		c.set_y(y);
		*(board + x * diameter + y) = 6;
		break;
	case 3:  // move left
		if (*(board + x * diameter + y - 1) == 3 || *(board + x * diameter + y - 1) == 4 || *(board + x * diameter + y - 1) == -3 || *(board + x * diameter + y - 1) == -2 || *(board + x * diameter + y - 1) == 1 || *(board + x * diameter + y - 1) == 2) {
			return;
		}
		if (*(board + x * diameter + y - 1) == 5) {
			return;
		}
		if (*(board + x * diameter + y - 1) == 6) {
			return;
		}
		*(board + x * diameter + y) = 0;
		y -= 1;
		c.set_y(y);
		*(board + x * diameter + y) = 6;
		break;
	case 4: //no move
		break;
	}
}

Vampire::Vampire() {
	Competitors::set_health(5);
	Competitors::set_attack((rand() % 2) + 2);
	Competitors::set_defense((rand() % 2));
	Competitors::set_health_potion(rand() % 3);
}

void Vampire::move(Competitors& c, int* board, int diameter, vector<Werewolf>& w, vector<Vampire>& v) {
	int x, y;
	x = c.get_x();
	y = c.get_y();
	int rn = rand() % 9;

	if (*(board + (x + 1) * diameter + y) == 6) {  //If enemy is below ...
		Competitors* tempw = locate_w(x + 1, y, w);
		attackenemy(c, *tempw);
	}
	if (*(board + x * diameter + y + 1) == 6) {   //If enemy is right ...
		Competitors* tempw = locate_w(x, y + 1, w);
		attackenemy(c, *tempw);
	}
	if (*(board + x * diameter + y - 1) == 6) {  //If enemy is left ...
		Competitors* tempw = locate_w(x, y - 1, w);
		attackenemy(c, *tempw);
	}
	if (*(board + (x - 1) * diameter + y) == 6) {   //If enemy is above ...
		Competitors* tempw = locate_w(x - 1, y, w);
		attackenemy(c, *tempw);
	}

	if (*(board + (x + 1) * diameter + y) == 5) {  //If friend is below ...
		Competitors* tempw = locate_v(x + 1, y, v);
		c.heal(c, *tempw);
	}
	if (*(board + x * diameter + y + 1) == 5) {   //If friend is right ...
		Competitors* tempw = locate_v(x, y + 1, v);
		c.heal(c, *tempw);
	}
	if (*(board + x * diameter + y - 1) == 5) {  //If friend is left ...
		Competitors* tempw = locate_v(x, y - 1, v);
		c.heal(c, *tempw);
	}
	if (*(board + (x - 1) * diameter + y) == 5) {   //If friend is above ...
		Competitors* tempw = locate_v(x - 1, y, v);
		c.heal(c, *tempw);
	}
	switch (rn) {
	case 0:   //move down
		if (*(board + (x + 1) * diameter + y) == 3 || *(board + (x + 1) * diameter + y) == 4 || *(board + (x + 1) * diameter + y) == -3 || *(board + (x + 1) * diameter + y) == -2 || *(board + (x + 1) * diameter + y) == 1 || *(board + (x + 1) * diameter + y) == 2) {
			return;
		}
		if (*(board + (x + 1) * diameter + y) == 5) {
			return;
		}
		if (*(board + (x + 1) * diameter + y) == 6) {
			return;
		}
		*(board + x * diameter + y) = 0;
		x += 1;
		c.set_x(x);
		*(board + x * diameter + y) = 5;
		break;
	case 1:   // move up
		if (*(board + (x - 1) * diameter + y) == 3 || *(board + (x - 1) * diameter + y) == 4 || *(board + (x - 1) * diameter + y) == -3 || *(board + (x - 1) * diameter + y) == -2 || *(board + (x - 1) * diameter + y) == 1 || *(board + (x - 1) * diameter + y) == 2) {
			return;
		}
		if (*(board + (x - 1) * diameter + y) == 5) {
			return;;
		}
		if (*(board + (x - 1) * diameter + y) == 6) {
			return;;
		}
		*(board + x * diameter + y) = 0;
		x -= 1;
		c.set_x(x);
		*(board + x * diameter + y) = 5;
		break;
	case 2:  //move right
		if (*(board + x * diameter + y + 1) == 3 || *(board + x * diameter + y + 1) == 4 || *(board + x * diameter + y + 1) == -3 || *(board + x * diameter + y + 1) == -2 || *(board + x * diameter + y + 1) == 1 || *(board + x * diameter + y + 1) == 2) {
			return;
		}
		if (*(board + x * diameter + y + 1) == 5) {
			return;
		}
		if (*(board + x * diameter + y + 1) == 6) {
			return;
		}
		*(board + x * diameter + y) = 0;
		y += 1;
		c.set_y(y);
		*(board + x * diameter + y) = 5;
		break;
	case 3:  // move left
		if (*(board + x * diameter + y - 1) == 3 || *(board + x * diameter + y - 1) == 4 || *(board + x * diameter + y - 1) == -3 || *(board + x * diameter + y - 1) == -2 || *(board + x * diameter + y - 1) == 1 || *(board + x * diameter + y - 1) == 2) {
			return;
		}
		if (*(board + x * diameter + y - 1) == 5) {
			return;
		}
		if (*(board + x * diameter + y - 1) == 6) {
			return;
		}
		*(board + x * diameter + y) = 0;
		y -= 1;
		c.set_y(y);
		*(board + x * diameter + y) = 5;
		break;
	case 4: //move diagonally up-left
		if (*(board + (x - 1) * diameter + y - 1) == 3 || *(board + (x - 1) * diameter + y - 1) == 4 || *(board + (x - 1) * diameter + y - 1) == -3 || *(board + (x - 1) * diameter + y - 1) == -2 || *(board + (x - 1) * diameter + y - 1) == 1 || *(board + (x - 1) * diameter + y - 1) == 2 || *(board + (x - 1) * diameter + y - 1) == -1 || *(board + (x - 1) * diameter + y - 1) == 5 || *(board + (x - 1) * diameter + y - 1) == 6)
			return;
		*(board + x * diameter + y) = 0;
		x -= 1;
		y -= 1;
		c.set_x(x);
		c.set_y(y);
		*(board + x * diameter + y) = 5;
		break;
	case 5: //move diagonally down-left
		if (*(board + (x + 1) * diameter + y - 1) == 3 || *(board + (x + 1) * diameter + y - 1) == 4 || *(board + (x + 1) * diameter + y - 1) == -3 || *(board + (x + 1) * diameter + y - 1) == -2 || *(board + (x + 1) * diameter + y - 1) == 1 || *(board + (x + 1) * diameter + y - 1) == 2 || *(board + (x + 1) * diameter + y - 1) == -1 || *(board + (x + 1) * diameter + y - 1) == 5 || *(board + (x + 1) * diameter + y - 1) == 6)
			return;
		*(board + x * diameter + y) = 0;
		x += 1;
		y -= 1;
		c.set_x(x);
		c.set_y(y);
		*(board + x * diameter + y) = 5;
		break;
	case 6: //move diagonally up-right
		if (*(board + (x - 1) * diameter + y + 1) == 3 || *(board + (x - 1) * diameter + y + 1) == 4 || *(board + (x - 1) * diameter + y + 1) == -3 || *(board + (x - 1) * diameter + y + 1) == -2 || *(board + (x - 1) * diameter + y + 1) == 1 || *(board + (x - 1) * diameter + y + 1) == 2 || *(board + (x - 1) * diameter + y + 1) == -1 || *(board + (x - 1) * diameter + y + 1) == 5 || *(board + (x - 1) * diameter + y + 1) == 6)
			return;
		*(board + x * diameter + y) = 0;
		x -= 1;
		y += 1;
		c.set_x(x);
		c.set_y(y);
		*(board + x * diameter + y) = 5;
		break;
	case 7: //move diagonally down-right
		if (*(board + (x + 1) * diameter + y + 1) == 3 || *(board + (x + 1) * diameter + y + 1) == 4 || *(board + (x + 1) * diameter + y + 1) == -3 || *(board + (x + 1) * diameter + y + 1) == -2 || *(board + (x + 1) * diameter + y + 1) == 1 || *(board + (x + 1) * diameter + y + 1) == 2 || *(board + (x + 1) * diameter + y + 1) == -1 || *(board + (x + 1) * diameter + y + 1) == 5 || *(board + (x + 1) * diameter + y + 1) == 6)
			return;
		*(board + x * diameter + y) = 0;
		x += 1;
		y += 1;
		c.set_x(x);
		c.set_y(y);
		*(board + x * diameter + y) = 5;
		break;
	case 8: //no move
		break;

	}
}

Competitors* locate_v(int x, int y, vector<Vampire>& v) {
	for (size_t i = 0; i < v.size(); ++i) {
		if ((x == (v[i].get_x())) && (y == (v[i].get_y())))
			return &v[i];
	}
	return nullptr;
}

Competitors* locate_w(int x, int y, vector<Werewolf>& w) {
	for (size_t i = 0; i < w.size(); ++i) {
		if ((x == (w[i].get_x())) && (y == (w[i].get_y())))
			return &w[i];
	}
	return nullptr;
}

void attackenemy(Competitors& v, Competitors& w) {
	int va, vd, vh, wa, wd, wh;
	va = v.get_attack();
	vd = v.get_defense();
	vh = v.get_health();
	wa = w.get_attack();
	wd = w.get_defense();
	wh = w.get_health();
	if (va > wd) {
		if (wh - (va - wd) < 0)
			w.set_health(0);
		else
			w.set_health(wh - (va - wd));
	}
	if (wa > vd) {
		if (vh - (wa - vd) < 0)
			v.set_health(0);
		else
			v.set_health(vh - (wa - vd));
	}
	return;
}
