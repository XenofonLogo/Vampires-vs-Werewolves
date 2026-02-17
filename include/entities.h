#pragma once

#include <cstdlib>
#include <string>
#include <vector>

using namespace std;

class Werewolf;
class Vampire;

class Competitors {
	int health = 5;
	int health_potion;
	int attack;
	int defense;
	int x = 0;
	int y = 0;
public:
	int get_x() const;
	int get_y() const;
	int get_health() const;
	int get_attack() const;
	int get_defense() const;
	int get_health_potion() const;
	void set_x(int n);
	void set_y(int n);
	void set_health(int n);
	void set_attack(int n);
	void set_defense(int n);
	void set_health_potion(int n);

	virtual void move(Competitors& c, std::vector<int>& board, int diameter, vector<Werewolf>& w, vector<Vampire>& v);
	void heal(Competitors& c1, Competitors& c2);
};

class Avatar : public Competitors {
private:
	int x = 0;
	int y = 0;
	string username;
	int team = 0;
	int magic_potion = 1;
public:
	void set_x(int n);
	void set_y(int n);
	int get_x() const;
	int get_y() const;
	void set_username(string str);
	void set_team(int a);
	void increase_magicpot_num();
	void diminish_magicpot_num();
	string get_username()const;
	int get_team()const;
	int get_magic_potion()const;
};

Competitors* locate_w(int, int, vector<Werewolf>&);
Competitors* locate_v(int, int, vector<Vampire>&);
void attackenemy(Competitors&, Competitors&);

class Werewolf : public Competitors {
public:
	Werewolf();
	void move(Competitors& c, std::vector<int>& board, int diameter, vector<Werewolf>& w, vector<Vampire>& v) override;
};

class Vampire : public Competitors {
public:
	Vampire();
	void move(Competitors& c, std::vector<int>& board, int diameter, vector<Werewolf>& w, vector<Vampire>& v) override;
};
