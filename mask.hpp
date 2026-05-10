#ifndef MASK_HPP_
#define MASK_HPP_
 
#include "types.hpp"
 
// Cree un masque sans information : toutes les cases a 0
void empty_mask(Mask mask);
 
// Reinitialise toutes les cases du masque a 0
void clear_mask(Mask mask);
 
// Retourne la valeur contenue dans la case (col, row) du masque
int get_mask(Mask mask, int row, int col);
 
// Modifie la valeur de la case du masque a val
void set_mask(Mask mask, int row, int col, int val);
 
#endif