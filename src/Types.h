#pragma once

enum class Color
{
    White,
    Black
};

enum class PieceType
{
    Pawn,
    Rook,
    Knight,
    Bishop,
    Queen,
    King
};

struct Position
{
    int row = 0;
    int col = 0;

    bool isValid() const
    {
        return row >= 0 && row <= 7 && col >= 0 && col  <= 7 ; //verify that position is valid

    }

    bool operator==(const Position& other) const
    {
        return row == other.row && col == other.col;
    }

    bool operator!=(const Position& other) const
    {
        return !(*this == other);
    }
};
