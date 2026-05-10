#ifndef TYPES_HPP
#define TYPES_HPP

enum NomPiece{
    King,
    Queen,
    Bishop,
    Night,
    Rook,
    Pawn,
    Empty
};

enum Color{
    blanc,
    noir,
    none
};

struct Piece{
    NomPiece Nom;
    Color color;
};

using Plateau = Piece[8][8];
using Mask = int[8][8];

struct Game {
    Plateau plateau;
    Color   turn;  
};

enum PlayerType {
    Human,
    Computer
};

struct Move {
    int r1, c1;   
    int r2, c2;   
};

struct CapturedPiece {
    Piece piece;           
    int move_number; 
};

struct CapturedList {
    CapturedPiece pieces[30];
    int count;  
};

struct Game {
    Plateau       plateau;
    Color         turn;         // couleur du joueur dont c'est le tour
    PlayerType    type_blanc;   // type du joueur blanc
    PlayerType    type_noir;    // type du joueur noir
    CapturedList  captured;     // liste des pieces prises
    History       history;
    int           move_count;   // nombre de coups joues depuis le debut
    bool          game_over;
    Color         winner;      // blanc, noir, ou NoColor (nulle)
};

struct HistoryEntry {
    Move mv;
    Piece captured; 
};

struct History {
    HistoryEntry entries[500];
    int count;
};

#endif