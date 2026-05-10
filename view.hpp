#ifndef VIEW_HPP_
#define VIEW_HPP_

#include "types.hpp"

// Retourne le caractere FEN de la piece p
char piece_to_char(Piece p);

// Affiche le contenu de la case (col, row) : lettre FEN ou '-'
void print_square(Plateau plateau, int row, int col);

// Affiche le plateau complet en mode texte simple
void print_board(Plateau plateau);

// Ecrit l'etat du plateau dans le fichier fname au format FEN
void write_FEN(Plateau plateau, const char* fname);

// Lit un fichier FEN de nom fname et charge le plateau (inverse de write)
void read_FEN(Plateau plateau, const char* fname);

// Positionne la couleur de fond du terminal (code 0-255)
void set_background(int color_code);

// Positionne la couleur du texte du terminal (code 0-255)
void set_foreground(int color_code);

// Remet les attributs du terminal a leur etat initial
void reset_colors();

// Affiche une case avec couleurs et symbole Unicode de la piece
void print_square_color(Plateau plateau, int row, int col);

// Affiche le plateau complet avec couleurs et symboles Unicode
void print_board_color(Plateau plateau);

// Affiche une case avec couleurs et fond colore selon le masque
void print_square_color(Plateau plateau, int row, int col, Mask mask);

// Affiche le plateau complet avec couleurs et informations du masque
void print_board_color(Plateau plateau, Mask mask);

#endif