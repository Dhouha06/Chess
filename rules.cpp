#include "rules.hpp"
#include "move.hpp"
#include "board.hpp"

static void find_king(Plateau plateau, Color color, int& row, int& col) {
    col = -1; 
    row = -1;
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (plateau[r][c].Nom == King && plateau[r][c].color == color) {
                col = c; 
                row = r; 
                return;
            }
}

static bool square_attacked_by(Plateau plateau, int tr, int tc, Color color) {
    Mask mask;
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++) {
            if (plateau[r][c].Nom == Empty) continue;
            if (plateau[r][c].color != color) continue;
            highlight_possible_moves(plateau, mask, r, c);
            if (mask[tr][tc] != 0) return true;
        }
    return false;
}

bool king_in_check(Plateau plateau, Color color) {
    int kc, kr;
    find_king(plateau, color, kc, kr);
    if (kc == -1) return false;
    Color opp = (color == blanc) ? noir : blanc;
    return square_attacked_by(plateau, kr, kc, opp);
}

bool no_legal_moves(Plateau plateau, Color color) {
    Mask mask;
    for (int r1 = 0; r1 < 8; r1++) {
        for (int c1 = 0; c1 < 8; c1++) {
            if (plateau[r1][c1].Nom == Empty) continue;
            if (plateau[r1][c1].color != color) continue;
            highlight_possible_moves(plateau, mask, r1, c1);
            for (int r2 = 0; r2 < 8; r2++) {
                for (int c2 = 0; c2 < 8; c2++) {
                    if (mask[r2][c2] == 0) continue;
                    Plateau tmp;
                    for (int i = 0; i < 8; i++)
                        for (int j = 0; j < 8; j++)
                            tmp[i][j] = plateau[i][j];
                    move_piece(tmp, r1, c1, r2, c2);
                    if (!king_in_check(tmp, color)) return false;
                }
            }
        }
    }
    return true;
}

bool king_in_checkmate(Plateau plateau, Color color) {
    return king_in_check(plateau, color) && no_legal_moves(plateau, color);
}

int compute_score(Plateau plateau, Color color) {
    int score = 0;
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++) {
            if (plateau[r][c].color != color) continue;
            switch (plateau[r][c].Nom) {
                case Pawn:   score += 1; break;
                case Night:  score += 3; break;
                case Bishop: score += 3; break;
                case Rook:   score += 5; break;
                case Queen:  score += 9; break;
                default: break;
            }
        }
    return score;
}