#pragma once
#include "Board.h"
#include "figures/Pawn.h"
//#include "Rook.h"
#include "Player.h"
#include <memory>
#include "figures/Rook.h"
#include "figures/Bishop.h"
#include "figures/Night.h"
#include "figures/Queen.h"
#include "figures/King.h"

class Game {
private:
	Board board;
	std::unique_ptr<Player> whitePlayer;
	std::unique_ptr<Player> blackPlayer;
	Color turn;
public:
	Game(const std::string& whiteName, const std::string& blackName);
	
	void print_board();

	std::string to_string_board();

	bool make_move(int fx, int fy, int tx, int ty);

	bool is_check(Color color, Board& board);

	bool is_move_left(Color color);

	void start_game();

	Color get_turn();
};
