#ifndef GAME_HPP_
#define GAME_HPP_

#include "types.hpp"

// Initialise la structure Game 
void init_game(Game& game, PlayerType type_b, PlayerType type_n);

// Ajoute la piece p a la liste des pieces prises de game
void add_captured(Game& game, Piece p);

// Affiche la liste des pieces prises pour les deux camps par noms des pieces 
void print_captured(const Game& game);

// Affiche le plateau, le tour et les pieces prises
void print_game(Game& game);

// Retourne vrai si le mouvement mv est valide pour le joueur courant 
bool test_run(const Game& game, Move mv);

// Demande au joueur humain de saisir un mouvement au format "e 2 e 4"  et retourne le Move correspondant (indices 0-7)
Move choose_mouvement_human(const Game& game);

// Effectue toutes les operations pour qu'un joueur humain joue un coup.
void one_run_human(Game& game);

// Choisit aleatoirement un coup valide pour le joueur courant.
Move choose_mouvement_computer(Game& game);

// Effectue toutes les operations pour qu'un joueur ordinateur joue.
void one_run_computer(Game& game);

// Fait jouer un coup au joueur courant (humain ou ordinateur) puis passe la main a l'autre joueur.
void one_run(Game& game);

#endif