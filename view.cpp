#include <iostream>
#include <fstream>
#include "view.hpp"
#include "types.hpp"
using namespace std;

char piece_to_char(Piece p) {
    char c;
    switch (p.Nom) {
        case King:   c = 'k'; break;
        case Queen:  c = 'q'; break;
        case Bishop: c = 'b'; break;
        case Night: c = 'n'; break;
        case Rook:   c = 'r'; break;
        case Pawn:   c = 'p'; break;
        default:     return '-';
    }
    return (p.color == blanc) ? (char)(c - 32) : c;
}

// Pieces blanches : U+2654-U+2659, noires : U+265A-U+265F
static const char* piece_to_unicode(Piece p) {
    if (p.Nom == Empty) return " ";
    if (p.color == blanc) {
        switch (p.Nom) {
            case King:   return "\u2654";
            case Queen:  return "\u2655";
            case Rook:   return "\u2656";
            case Bishop: return "\u2657";
            case Night: return "\u2658";
            case Pawn:   return "\u2659";
            default:     break;
        }
    } else {
        switch (p.Nom) {
            case King:   return "\u265A";
            case Queen:  return "\u265B";
            case Rook:   return "\u265C";
            case Bishop: return "\u265D";
            case Night: return "\u265E";
            case Pawn:   return "\u265F";
            default:     break;
        }
    }
    return " ";
}

// Retourne la couleur de fond de la case (col, row) sans masque
// Cases claires (col+row pair) : sable (214), sombres (94)
static int square_bg(int row, int col) {
    return ((col + row) % 2 == 0) ? 94 : 214;
}

// Retourne la couleur de fond correspondant a la valeur du masque
// 1=bleu, 2=rouge, 3=vert, 4=bleu clair, 5=jaune, 6=magenta, 7=orange
static int mask_bg(int val) {
    switch (val) {
        case 1: return 27;
        case 2: return 196;
        case 3: return 46;
        case 4: return 51;
        case 5: return 226;
        case 6: return 201;
        case 7: return 208;
        default: return -1;
    }
}

// Retourne la piece correspondant au caractere FEN c
static Piece char_to_piece(char c) {
    Piece p;
    p.color = (c >= 'A' && c <= 'Z') ? blanc : noir;
    char lc = (p.color == blanc) ? (char)(c + 32) : c;
    switch (lc) {
        case 'k': p.Nom = King;   break;
        case 'q': p.Nom = Queen;  break;
        case 'b': p.Nom = Bishop; break;
        case 'n': p.Nom = Night; break;
        case 'r': p.Nom = Rook;   break;
        case 'p': p.Nom = Pawn;   break;
        default:  p.Nom = Empty;  p.color = none; break;
    }
    return p;
}

void print_square(Plateau plateau, int row, int col) {
    cout<< piece_to_char(plateau[row][col]);
}

void print_board(Plateau plateau) {
    cout<< "  a b c d e f g h" <<endl;
    for (int row = 7; row >= 0; row--) {
        cout<< (row + 1) << " ";
        for (int col = 0; col < 8; col++) {
            print_square(plateau, row, col);
            cout<< " ";
        }
        cout<< (row + 1) <<endl;
    }
    cout<< "  a b c d e f g h" <<endl;
}

void write_FEN(Plateau plateau, const char* fname) {
    ofstream fic(fname);
    for (int row = 7; row >= 0; row--) {
        int empty_count = 0;
        for (int col = 0; col < 8; col++) {
            if (plateau[row][col].Nom == Empty) {
                empty_count++;
            } else {
                if (empty_count > 0) {
                    fic << empty_count;
                    empty_count = 0;
                }
                fic << piece_to_char(plateau[row][col]);
            }
        }
        if (empty_count > 0) fic << empty_count;
        if (row > 0) fic << "/";
    }
    fic <<endl;
    fic.close();
}

void read_FEN(Plateau plateau, const char* fname) {
    Piece vide; 
    vide.Nom = Empty; 
    vide.color = none;
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            plateau[i][j] = vide;
    char c;
    int row = 7; 
    int col = 0;
    while (fic.get(c) && row >= 0) {
        if (c == '/') {
            row--;
            col = 0;
        } else if (c >= '1' && c <= '8') {
            col =col+ (c - '0');   // cases vides consecutives
        } else if (c == '\n' || c == '\r' || c == ' ') {
            break;     
        } else {
            plateau[row][col] = char_to_piece(c);
            col++;
        }
    }
    fic.close();
}

void set_background(int color_code) {
    cout << "\x1b[48;5;" << color_code << "m";
}

void set_foreground(int color_code) {
    cout << "\x1b[38;5;" << color_code << "m";
}

void reset_colors() {
    cout << "\x1b[0m";
}

void print_square_color(Plateau plateau, int row, int col) {
    Piece p = plateau[row][col];
    set_background(square_bg(row, col));
    if (p.Nom != Empty)
        set_foreground((p.color == blanc) ? 15 : 0);
    cout << " " << piece_to_unicode(p) << " ";
    reset_colors();
}

void print_board_color(Plateau plateau) {
    cout << "   a  b  c  d  e  f  g  h" <<endl;
    for (int row = 7; row >= 0; row--) {
        cout << (row + 1) << " ";
        for (int col = 0; col < 8; col++)
            print_square_color(plateau, row, col);
        cout << " " << (row + 1) <<endl;
    }
    cout << "   a  b  c  d  e  f  g  h" <<endl;
}

void print_square_color(Plateau plateau, int row, int col, Mask mask) {
    Piece p   = plateau[row][col];
    int   val = mask[row][col];
    int   bg  = (val != 0) ? mask_bg(val) : square_bg(row, col);
    set_background(bg);
    if (p.Nom != Empty)
        set_foreground((p.color == blanc) ? 15 : 0);
    cout << " " << piece_to_unicode(p) << " ";
    reset_colors();
}

void print_board_color(Plateau plateau, Mask mask) {
    cout << "   a  b  c  d  e  f  g  h" <<endl;
    for (int row = 7; row >= 0; row--) {
        cout << (row + 1) << " ";
        for (int col = 0; col < 8; col++)
            print_square_color(plateau, row, col, mask);
        cout << " " << (row + 1) <<endl;
    }
    cout << "   a  b  c  d  e  f  g  h" <<endl;
}