#ifndef MOVE_HPP_
#define MOVE_HPP_

#include "types.hpp"

void highlight_possible_moves(Plateau plateau, Mask mask, int col, int row);
void highlight_possible_moves_king(Plateau plateau, Mask mask, int row, int col, int val);
void highlight_possible_moves_rook(Plateau plateau, Mask mask, int row, int col, int val);
void highlight_possible_moves_bishop(Plateau plateau, Mask mask, int row, int col, int val);
void highlight_possible_moves_queen(Plateau plateau, Mask mask, int row, int col, int val);
void highlight_possible_moves_knight(Plateau plateau, Mask mask, int row, int col, int val);
void highlight_possible_moves_pawn(Plateau plateau, Mask mask, int row, int col, int val);
void highlight_movable_pieces(Plateau plateau, Mask mask,Color color, int val);
void highlight_attacked_pieces(Plateau plateau, Mask mask,Color my_color,int val_attacked, int val_safe);
void highlight_take_pieces(Plateau plateau, Mask mask,int row, int col, int val);
void mask_choices_menu();
void mask_choices(Plateau plateau, Color color);

#endif 