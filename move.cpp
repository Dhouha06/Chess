#include "move.hpp"
#include "mask.hpp"
#include "board.hpp"
#include "view.hpp"
#include <iostream>
#include <cstdlib>
using namespace std;

static bool in_bounds(int row , int col){
    return col>=0 && col<8 && row>=0 && row<8;
}

static bool isEmpty(Plateau plateau ,int row , int col){
    return plateau[row][col].Nom == Empty ;
}

static bool is_enemy(Plateau plateau ,int row , int col , Color pcolor){
    return plateau[row][col].Nom != Empty && plateau[row][col].color != pcolor;
}

static void slide(Plateau plateau, Mask mask ,int row, int col, int val, int direction[][2], int nb_direc){
    Color pcolor = plateau[row][col].color;
    for (int d=0;d<nb_direc;d++){
        int dc = direction[d][0];
        int dr = direction[d][1];
        int nc = col+ dc;
        int nr = row+ dr;
        while (in_bounds(nr,nc)){
            if (isEmpty(plateau,nr,nc)){ 
                set_mask(mask,nr,nc,val);
            } else if (is_enemy(plateau,nr,nc,pcolor)){
                set_mask(mask,nr,nc,val);
                break;
            } else{
                break;
            }
            nc=nc+dc;
            nr=nr+dr;
        } 
    }
}

void highlight_possible_moves(Plateau plateau, Mask mask, int row, int col){
    clear_mask(mask);
    if (!in_bounds(row,col)) return;
    Piece p = get_square(plateau, row, col);
    if (p.Nom == Empty) return ;

    switch (p.Nom){
        case King: highlight_possible_moves_king(plateau, mask, row, col, 1); break;
        case Queen: highlight_possible_moves_queen(plateau, mask, row, col, 1); break;
        case Bishop: highlight_possible_moves_bishop(plateau, mask, row, col, 1); break;
        case Night: highlight_possible_moves_knight(plateau, mask, row, col, 1); break;
        case Rook: highlight_possible_moves_rook(plateau, mask, row, col, 1); break;
        case Pawn: highlight_possible_moves_pawn(plateau, mask, row, col, 1); break;
        default: break;
    }
}

void highlight_possible_moves_king(Plateau plateau, Mask mask, int row, int col, int val){
    Color pcolor = plateau[row][col].color;

    int direction[8][2]={
        {-1,1},{0,1},{1,1},{-1,0},{-1,1},{1,0},{1,-1},{0,-1}
    };

    for (int d=0;d<8;d++){
        int nc = col+ direction[d][0];
        int nr = row+ direction[d][1];
        if (!in_bounds(nc,nr)) continue;
        if (isEmpty(plateau,nr,nc) || is_enemy(plateau,nr,nc,pcolor)) set_mask(mask,nr,nc,val);
    }
}

void highlight_possible_moves_rook(Plateau plateau, Mask mask, int row, int col, int val){
    Color pcolor = plateau[row][col].color;

    int direction[4][2]={
        {0,1},{0,-1},{1,0},{-1,0},
    };

    for (int d=0;d<4;d++){
        int dc = direction[d][0];
        int dr = direction[d][1];
        int nc = col+ dc;
        int nr = row+ dr;
        while (in_bounds(nr,nc)){
            if (isEmpty(plateau,nr,nc)){ 
                set_mask(mask,nr,nc,val);
            } else {
                if (is_enemy(plateau,nr,nc,pcolor))
                    set_mask(mask,nr,nc,val);    
                break;
            }
            nc=nc+dc;
            nr=nr+dr;
        } 
    }
}

void highlight_possible_moves_bishop(Plateau plateau, Mask mask, int row, int col, int val){
    int direction[4][2]={
        {1,1},{-1,-1},{1,-1},{-1,1}
    };
    slide(plateau,mask,row,col,val,direction,4);
}

void highlight_possible_moves_queen(Plateau plateau, Mask mask, int row, int col, int val){
    highlight_possible_moves_bishop(plateau,mask,row,col,val);
    highlight_possible_moves_rook(plateau,mask,row,col,val);
}

void highlight_possible_moves_knight(Plateau plateau, Mask mask,int row, int col, int val) {
    Color pcolor = plateau[row][col].color;
 
    int saut[8][2] = {
        {-2,1},{-1,2},{1,2},{2,1},{2,-1},{1,-2},{-1,-2},{-2,-1}
    };
 
    for (int j = 0; j < 8; j++) {
        int nc = col + saut[j][0];
        int nr = row + saut[j][1];
        if (!in_bounds(nc, nr)) continue;
        if (isEmpty(plateau, nr, nc) || is_enemy(plateau, nr, nc, pcolor))
            set_mask(mask, nr, nc, val);
    }
}

void highlight_possible_moves_pawn(Plateau plateau, Mask mask,int row, int col, int val) {
    Color my_color = plateau[row][col].color;
    int direction  = (my_color == blanc) ?  1 : -1;
    int start_row = (my_color == blanc) ?  1 :  6;
    int nr = row + direction;

    if (in_bounds(nr, col) && isEmpty(plateau, nr, col)) {
        set_mask(mask, nr, col, val);
        int nr2 = row + 2 * direction;
        if (row == start_row && in_bounds(nr2, col) && isEmpty(plateau, nr2, col))
            set_mask(mask, nr2, col, val);
    }
    int diag_cols[2] = {col - 1, col + 1};
    for (int i = 0; i < 2; i++) {
        int nc = diag_cols[i];
        if (in_bounds(nr, nc) && is_enemy(plateau, nr, nc, my_color))
            set_mask(mask, nr, nc, val);
    }
}

static bool has_moves(Plateau plateau, Mask tmp_mask, int row, int col) {
    highlight_possible_moves(plateau, tmp_mask, row, col);
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (tmp_mask[r][c] != 0) return true;
    return false;
}

static bool can_reach(Plateau plateau, Mask tmp_mask,int row, int col, int tr, int tc) {
    highlight_possible_moves(plateau, tmp_mask, row, col);
    return tmp_mask[tr][tc] != 0;
}

void highlight_movable_pieces(Plateau plateau, Mask mask,Color color, int val) {
    Mask tmp;
    clear_mask(mask);
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (plateau[row][col].Nom   == Empty) continue;
            if (plateau[row][col].color != color) continue;
            if (has_moves(plateau, tmp, row, col))
                set_mask(mask, row, col, val);
        }
    }
}

void highlight_attacked_pieces(Plateau plateau, Mask mask, Color my_color,int val_attacked, int val_safe) {
    Mask tmp;
    clear_mask(mask);
 
    //marquer toutes les pieces adverses avec val_safe
    Color opp = (my_color == blanc) ? noir : blanc;
    if (val_safe != 0) {
        for (int row = 0; row < 8; row++)
            for (int col = 0; col < 8; col++)
                if (plateau[row][col].Nom   != Empty &&
                    plateau[row][col].color == opp)
                    set_mask(mask, col, row, val_safe);
    }
 
    //pour chaque piece de my_color, calculer ses cibles + surcharger les cases adverses atteignables avec val_attacked
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (plateau[row][col].Nom   == Empty) continue;
            if (plateau[row][col].color != my_color) continue;
            highlight_possible_moves(plateau, tmp, row, col);
            for (int tr = 0; tr < 8; tr++)
                for (int tc = 0; tc < 8; tc++)
                    if (tmp[tr][tc] != 0 &&
                        plateau[tr][tc].Nom   != Empty &&
                        plateau[tr][tc].color == opp)
                        set_mask(mask, tr, tc, val_attacked);
        }
    }
}

void highlight_take_pieces(Plateau plateau, Mask mask,int row, int col, int val) {
    Mask tmp;
    clear_mask(mask);
    if (!in_bounds(col, row)) return;
    Piece target = plateau[row][col];
    if (target.Nom == Empty) return;
    Color opp = (target.color == blanc) ? noir : blanc;
 
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (plateau[r][c].Nom   == Empty) continue;
            if (plateau[r][c].color != opp)   continue;
            if (can_reach(plateau, tmp, r, c, col, row))
                set_mask(mask, r, c, val);
        }
    }
}

void mask_choices_menu() {
    cout << "--- Masques disponibles ---";
    cout << "1. Deplacements possibles d'une piece (saisir colonne et rangee)" ;
    cout << "2. Pieces de ma couleur pouvant se deplacer" ;
    cout << "3. Pieces adverses pouvant etre prises" ;
    cout << "4. Pieces adverses pouvant prendre une de mes pieces (saisir colonne et rangee)" ;
    cout << "0. Quitter le menu" ;
}

void mask_choices(Plateau plateau, Color color) {
    Mask mask;
    int  choix = -1;
 
    while (choix != 0) {
        mask_choices_menu();
        cout << "Votre choix : ";
        cin >> choix;
 
        switch (choix) {
            case 1: {
                char col_c; 
                int row_i;
                cout << "Colonne (a-h) et rangee (1-8) : ";
                cin >> col_c >> row_i;
                int col = col_c - 'a';
                int row = row_i - 1;
                highlight_possible_moves(plateau, mask, row, col);
                set_mask(mask, row, col, 7);
                print_board_color(plateau, mask);
                break;
            }
            case 2:
                highlight_movable_pieces(plateau, mask, color, 3);
                print_board_color(plateau, mask);
                break;
            case 3:
                highlight_attacked_pieces(plateau, mask, color, 2, 3);
                print_board_color(plateau, mask);
                break;
            case 4: {
                char col_c; 
                int row_i;
                cout << "Colonne (a-h) et rangee (1-8) de la piece a proteger : ";
                cin >> col_c >> row_i;
                int col = col_c - 'a';
                int row = row_i - 1;
                highlight_take_pieces(plateau, mask, row, col, 4);
                set_mask(mask, row, col, 7);
                print_board_color(plateau, mask);
                break;
            }
            case 0:
                cout << "Fin du menu." << endl;
                break;
            default:
                cout << "Choix invalide." << endl;
                break;
        }
    }
}