#pragma once
#include <array>
#include <memory>
#include "Piece.h"
#include "Types.h"

class Board
{
public:
    Board() = default;
    const Piece* getPieceAt(const Position& pos) const;
    void print() const;

private:
    std::array<std::array<std::unique_ptr<Piece>, 8>, 8> m_grid;
};
