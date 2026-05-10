// Usage : ./main          -> humain vs humain
//         ./main hc       -> humain vs ordinateur
//         ./main cc [N]   -> ordinateur vs ordinateur (defaut 50 coups max)

#include <iostream>
#include <cstring>
#include <cstdlib>
#include "board.hpp"
#include "view.hpp"
#include "mask.hpp"
#include "move.hpp"
#include "game.hpp"
#include "historique.hpp"
#include "rules.hpp"

using namespace std;

// Affiche le resultat final de la partie
static void print_result(Game& game) {
    cout << endl << "=== FIN DE PARTIE ===" << endl;
    print_board_color(game.plateau);
    print_captured(game);
    cout << "Nombre de coups joues : " << game.move_count << endl;
    cout << "Score blanc : " << compute_score(game.plateau, blanc) << endl;
    cout << "Score noir  : " << compute_score(game.plateau, noir)  << endl;
    if (game.winner == none)
        cout << "Resultat : NUL" << endl;
    else
        cout << "Vainqueur : " << (game.winner == blanc ? "BLANCS" : "NOIRS") << endl;
}

// Verifie les conditions d'arret apres chaque coup (vrai si la partie est terminee)
static bool check_end(Game& game) {
    Color current = game.turn;
    Color opp = (current == blanc) ? noir : blanc;

    // Echec et mat
    if (king_in_checkmate(game.plateau, current)) {
        game.game_over = true;
        game.winner = opp;
        cout << "ECHEC ET MAT ! Les " ;
        cout<< (opp == blanc ? "blancs" : "noirs") << " gagnent." << endl;
        return true;
    }

    // Pat
    if (!king_in_check(game.plateau, current) && no_legal_moves(game.plateau, current)) {
        game.game_over = true;
        game.winner = none;
        cout << "PAT ! Partie nulle." << endl;
        return true;
    }

    // Echec simple 
    if (king_in_check(game.plateau, current))
        cout << "ECHEC au roi ";
        cout<< (current == blanc ? "blanc" : "noir") << " !" << endl;

    // Limite de 50 coups
    if (game.move_count >= 50) {
        game.game_over = true;
        int sb = compute_score(game.plateau, blanc);
        int sn = compute_score(game.plateau, noir);
        if (sb > sn) game.winner = blanc;
        else if (sn > sb) game.winner = noir;
        else game.winner = none;
        cout << "50 coups atteints. Fin de partie par limite." << endl;
        return true;
    }

    return false;
}

// Boucle de jeu principale
static void play(Game& game) {
    while (!game.game_over) {
        one_run(game);
        if (check_end(game)) break;
    }
    print_result(game);
    cout << endl << "Voulez-vous revoir la partie ? (o/n) : ";
    char rep; 
    cin >> rep;
    if (rep == 'o' || rep == 'O')
        play_historique(game);
}

int main(int argc, char* argv[]) {
    Game game;
    if (argc >= 2 && strcmp(argv[1], "hc") == 0) {
        init_game(game, Human, Computer);
        cout << "=== Humain (blanc) vs Ordinateur (noir) ===" << endl;
    } else if (argc >= 2 && strcmp(argv[1], "cc") == 0) {
        init_game(game, Computer, Computer);
        cout << "=== Ordinateur vs Ordinateur ===" << endl;
    } else {
        init_game(game, Human, Human);
        cout << "=== Humain vs Humain ===" << endl;
    }

    play(game);
    return 0;
}