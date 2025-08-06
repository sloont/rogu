#include "Map.hpp"

#include <iostream>

#include "libtcod.hpp"

extern tcod::Console g_console;

Map::Map(const int width, const int height)
   : width(width),
     height(height)
{
   tiles = new Tile[ width * height ];

   setWall(30, 22);
   setWall(50, 22);
}

Map::~Map()
{
   delete [] tiles;
}

bool Map::isWall(int x, int y) const
{
   return !tiles[ x + y * width ].canWalk;
}

void Map::setWall(int x, int y)
{
   tiles[ x + y * width ].canWalk = false;
}

void Map::render() const
{
   static constexpr TCOD_ColorRGB darkWall{0, 0, 100};
   static constexpr TCOD_ColorRGB darkGround{50, 50, 150};

   for (int x = 0; x < width; x++) {
     for (int y = 0; y < height; y++) {
       g_console.at({x, y}).bg = isWall(x, y) ? darkWall : darkGround;
     }
   }
}

