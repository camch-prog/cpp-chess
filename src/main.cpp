#include "Board.h"

int main()
{
    Board board;
    board.setupInitialPosition();
    board.movePiece({6, 4}, {4, 4});
    board.print();
    return 0;
}
