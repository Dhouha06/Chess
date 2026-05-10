#include "board.hpp"

void Empty_BOARD(Plateau plateau){
    int i,j;
    for (i=0;i<8;i++){
        for (j=0;j<8;j++){
            plateau[i][j]={Empty,none};
        }
    }
}

Piece get_square(Plateau plateau,int row,int col){
    return plateau[row][col];
}

Piece set_square(Plateau plateau,int row,int col,Piece piece){
    return plateau[row][col]=piece;
}

void start(Plateau plateau){
    Empty_BOARD(plateau);
    for (int i=0;i<8;i++){
        plateau[1][i]={Pawn,blanc};
        plateau[6][i]={Pawn,noir};
    }
    plateau[0][0]={Rook,blanc};
    plateau[0][7]={Rook,blanc};
    plateau[7][0]={Rook,noir};
    plateau[7][7]={Rook,noir};

    plateau[0][1]={Night,blanc};
    plateau[0][6]={Night,blanc};
    plateau[7][1]={Night,noir};
    plateau[7][6]={Night,noir};

    plateau[0][2]={Bishop,blanc};
    plateau[0][5]={Bishop,blanc};
    plateau[7][2]={Bishop,noir};
    plateau[7][5]={Bishop,noir};

    plateau[0][4]={King,blanc};
    plateau[0][3]={Queen,blanc};
    plateau[7][4]={King,noir};
    plateau[7][3]={Queen,noir};
}

Piece move_piece(Plateau plateau,int r1,int c1,int r2,int c2){
    Piece p =plateau[r1][c1];
    plateau[r2][c2]=p;
    plateau[r1][c1].Nom=Empty;
    return p;
}
