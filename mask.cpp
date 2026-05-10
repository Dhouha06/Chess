#include "mask.hpp"

void empty_mask(Mask mask) {
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            mask[i][j] = 0;
}

void clear_mask(Mask mask) {
    empty_mask(mask);
}

int get_mask(Mask mask, int row, int col) {
    return mask[row][col];
}

void set_mask(Mask mask, int row, int col, int val) {
    mask[row][col] = val;
}