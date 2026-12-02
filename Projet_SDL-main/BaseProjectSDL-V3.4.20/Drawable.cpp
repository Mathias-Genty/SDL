#include "Drawable.h"

void Drawable::SetPosition(Vector2 newPosition, Vector2 anchor)
{
    
    newPosition.x = newPosition.x - anchor.x * m_size.x;
    newPosition.y = newPosition.y - anchor.y * m_size.y;
    
    m_position = newPosition;
    m_anchor = anchor;
}

Vector2 Drawable::GetPosition(Vector2 anchor)
{
    return Vector2(m_position.x + anchor.x, m_position.y + anchor.y);
}