#pragma once
#include<string>
#include"Piece.h"

class Player {
	std::string name;
	Color color;
public:
	Player(const std::string& n, Color c) : name(n), color(c) {};
	inline std::string get_name() const { return this->name; };
	inline Color get_color() const { return this->color; }
};