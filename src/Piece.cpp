#include "Piece.h"

Piece::Piece(Color color) : m_color(color)
{

}

Color Piece::getColor() const
{
    return m_color;
}
