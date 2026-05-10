#include <iostream>
#include "historique.hpp"
#include "board.hpp"
#include "view.hpp"

using namespace std;

void MAJ_historique(Game& game, Move mv, Piece captured) {
    if (game.history.count >= 500) return;
    game.history.entries[game.history.count].mv = mv;
    game.history.entries[game.history.count].captured = captured;
    game.history.count++;
}

void play_historique(Game& game) {
    Plateau tmp;
    start(tmp);
    cout << "=== Replay de la partie (" << game.history.count;
    cout<< " coups) ===" << endl;
    print_board_color(tmp);

    for (int i = 0; i < game.history.count; i++) {
        Move mv = game.history.entries[i].mv;
        move_piece(tmp, mv.r1, mv.c1, mv.r2, mv.c2);
        cout << "Coup " << (i+1) << " : ";
        cout<< (char)('a'+mv.c1) << (mv.r1+1);
        cout<< " -> ";
        cout<< (char)('a'+mv.c2) << (mv.r2+1) << endl;
        print_board_color(tmp);
    }
}

void backtrack_historique(Game& game, int n) {
    if (n <= 0 || n > game.history.count) return;
    int target = game.history.count - n;

    // Reconstruire le plateau depuis zero jusqu'a target coups
    start(game.plateau);
    for (int i = 0; i < target; i++) {
        Move mv = game.history.entries[i].mv;
        move_piece(game.plateau, mv.r1, mv.c1, mv.r2, mv.c2);
    }
    // Retirer les n derniers coups de l'historique et des captures
    game.history.count = target;
    game.move_count   -= n;
    // Recalculer les captures en retirant celles qui avaient ete faites
    for (int i = game.captured.count - 1; i >= 0; i--)
        if (game.captured.pieces[i].move_number > game.move_count)
            game.captured.count = i;
        else
            break;

    // Remettre le tour au bon joueur
    game.turn = (target % 2 == 0) ? blanc : noir;
    cout << n << " coup(s) annule(s). Retour au coup ";
    cout<< game.move_count << "." << endl;
    print_board_color(game.plateau);
}