#ifndef BOARD_HPP_
#define BOARD_HPP_

#include "types.hpp"

void Empty_BOARD(Plateau plateau);
Piece get_square(Plateau plateau,int row,int col);
Piece set_square(Plateau plateau,int row,int col,Piece piece);
void start(Plateau plateau);
Piece move_piece(Plateau plateau,int r1,int c1,int r2,int c2);

#endif 