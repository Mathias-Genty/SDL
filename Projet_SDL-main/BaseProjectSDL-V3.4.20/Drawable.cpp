#include "Drawable.h"

void Drawable::SetPosition(Vector2 newPosition, Vector2 anchor)
{
    
    newPosition.x = newPosition.x * anchor.x;
    newPosition.y = newPosition.y * anchor.y;
    
    m_position = newPosition;
    m_anchor = anchor;
}