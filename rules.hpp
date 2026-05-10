#ifndef RULES_HPP_
#define RULES_HPP_

#include "types.hpp"

// Retourne vrai si le roi de la couleur color est en echec
bool king_in_check(Plateau plateau, Color color);

// Retourne vrai si le roi de color est en echec et mat
bool king_in_checkmate(Plateau plateau, Color color);

// Calcule le score d'un joueur : somme des points de ses pieces restantes
// Pion=1, Cavalier=3, Fou=3, Tour=5, Dame=9, Roi=0
int compute_score(Plateau plateau, Color color);

// Retourne vrai si le joueur color n'a aucun coup legal disponible (pour detecter pat et mat))
bool no_legal_moves(Plateau plateau, Color color);

#endif 