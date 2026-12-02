ivec3 CellOf(vec3 p, float inversCellSize)
{
    return ivec3(floor(p.xyz * inversCellSize));
}

uint HashCell(ivec3 cell)
{
    return uint(cell.x) * 28579u + uint(cell.y) * 58229u + uint(cell.z) * 82759u;
}

uint KeyOf(uint hash, uint tableSize)
{
    return hash % tableSize;
}
