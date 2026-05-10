#include <iostream>
#include <cstdlib>
#include <ctime>
#include "game.hpp"
#include "board.hpp"
#include "view.hpp"
#include "mask.hpp"
#include "move.hpp"

using namespace std;

void init_game(Game& game, PlayerType type_b, PlayerType type_n) {
    start(game.plateau);
    game.turn            = blanc;
    game.type_blanc      = type_b;
    game.type_noir       = type_n;
    game.captured.count  = 0;
    game.history.count   = 0;
    game.move_count      = 0;
    game.game_over       = false;
    game.winner          = none;
    srand((unsigned int)time(nullptr));
}

void add_captured(Game& game, Piece p) {
    if (game.captured.count >= 30) return;
    game.captured.pieces[game.captured.count].piece = p;
    game.captured.pieces[game.captured.count].move_number = game.move_count;
    game.captured.count++;
}
 
static const char* piece_name(NomPiece nom) {
    switch (nom) {
        case King: return "Roi";
        case Queen: return "Dame";
        case Bishop: return "Fou";
        case Night: return "Cavalier";
        case Rook: return "Tour";
        case Pawn: return "Pion";
        default: return "?";
    }
}

void print_captured(const Game& game) {
    cout << "  Blanches prises : ";
    int n = 0;
    for (int i = 0; i < game.captured.count; i++)
        if (game.captured.pieces[i].piece.color == blanc) {
            cout << piece_name(game.captured.pieces[i].piece.Nom) << " ";
            n++;
        }
    if (n == 0) cout << "aucune";
    cout << endl;
 
    cout << "  Noires prises   : ";
    n = 0;
    for (int i = 0; i < game.captured.count; i++)
        if (game.captured.pieces[i].piece.color == noir) {
            cout << piece_name(game.captured.pieces[i].piece.Nom) << " ";
            n++;
        }
    if (n == 0) cout << "aucune";
    cout << endl;
}

void print_game(Game& game) {
    cout << "--- Coup " << game.move_count << " - Tour des ";
    cout<< (game.turn == blanc ? "BLANCS" : "NOIRS") << " ---" << endl;
    print_board_color(game.plateau);
    print_captured(game);
    cout << endl;
}

// Joueur humain
bool test_run(Game& game, Move mv) {
    if (mv.c1 < 0 || mv.c1 > 7 || mv.r1 < 0 || mv.r1 > 7) return false;
    if (mv.c2 < 0 || mv.c2 > 7 || mv.r2 < 0 || mv.r2 > 7) return false;
    Piece p = get_square(game.plateau, mv.r1, mv.c1);
    if (p.Nom == Empty || p.color != game.turn) return false;
    Mask mask;
    highlight_possible_moves(game.plateau, mask, mv.r1, mv.c1);
    return get_mask(mask, mv.r2, mv.c2) != 0;
}
 
Move choose_mouvement_human(Game& game) {
    Move mv;
    int  row1, row2;
    char col1, col2;
    while (!test_run(game, mv)) {
        cout << "Votre coup (ex: e2 e4) : ";
        cin >> row1 >> col1 >> row2 >> col2;
        mv = {row1-1, col1-'a', row2-1, col2-'a'};
        if (!test_run(game, mv))
            cout << "Coup invalide, recommencez." << endl;
    };
    return mv;
}
 
static void apply_move(Game& game, Move mv) {
    Piece target = get_square(game.plateau, mv.r2, mv.c2);
    if (target.Nom != Empty)
        add_captured(game, target);
 
    if (game.history.count < 500) {
        game.history.entries[game.history.count].mv = mv;
        game.history.entries[game.history.count].captured = target;
        game.history.count++;
    }
 
    move_piece(game.plateau, mv.r1, mv.c1, mv.r2, mv.c2);
    game.move_count++;
    game.turn = (game.turn == blanc) ? noir : blanc;
}
 
void one_run_human(Game& game) {
    print_game(game);
    mask_choices(game.plateau, game.turn);
    Move mv = choose_mouvement_human(game);
    apply_move(game, mv);
}
 
// Joueur ordinateur
bool choose_mouvement_computer(Game& game, Move& mv) {
    Mask mask;
    int pcol[16], prow[16], nb = 0;
 
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            Piece p = game.plateau[r][c];
            if (p.Nom == Empty || p.color != game.turn) continue;
            highlight_possible_moves(game.plateau, mask, r, c);
            bool has = false;
            for (int i = 0; i < 8 && !has; i++)
                for (int j = 0; j < 8 && !has; j++)
                    if (mask[i][j] != 0) has = true;
            if (has) { pcol[nb] = c; prow[nb] = r; nb++; }
        }
    }
    if (nb == 0) return false;
    int idx = rand() % nb;
    mv.c1 = pcol[idx]; 
    mv.r1 = prow[idx];
 
    highlight_possible_moves(game.plateau, mask, mv.r1, mv.c1);
    int dcol[64], drow[64], nd = 0;
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (mask[r][c] != 0) { dcol[nd] = c; drow[nd] = r; nd++; }
 
    int d = rand() % nd;
    mv.c2 = dcol[d]; 
    mv.r2 = drow[d];
    return true;
}
 
void one_run_computer(Game& game) {
    print_game(game);
    cout << "Ordinateur (" << (game.turn == blanc ? "BLANC" : "NOIR");
    cout<< ") joue..." << endl;
    Move mv;
    if (!choose_mouvement_computer(game, mv)) {
        cout << "Aucun coup possible." << endl;
        game.game_over = true;
        game.winner = (game.turn == blanc) ? noir : blanc;
        return;
    }
    cout << "Coup : " << (mv.r1+1) << (char)('a'+mv.c1);
    cout<< " -> " << (mv.r2+1) << (char)('a'+mv.c2) << endl;
    apply_move(game, mv);
}
 
// Boucle de jeu principale
void one_run(Game& game) {
    if (game.game_over) return;
    PlayerType type = (game.turn == blanc) ? game.type_blanc : game.type_noir;
    if (type == Human) one_run_human(game);
    else one_run_computer(game);
}