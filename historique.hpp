#ifndef HISTORIQUE_HPP_
#define HISTORIQUE_HPP_

#include "types.hpp"

// Met a jour l'historique avec le mouvement mv et la piece prise captured
void MAJ_historique(Game& game, Move mv, Piece captured);

// Rejoue la partie depuis le debut en affichant le plateau apres chaque coup
void play_historique(Game& game);

// Annule les n derniers coups en mettant a jour le plateau et l'historique
void backtrack_historique(Game& game, int n);

#endif 