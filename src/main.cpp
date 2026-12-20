#include "Board.h"
#include "Rook.h"
#include <memory>

int main()
{
    Board board;

    board.placePiece({0, 0},std::make_unique<Rook>(Color::Black));
    board.placePiece({7, 0},std::make_unique<Rook>(Color::White));

    board.print();
    return 0;
}
