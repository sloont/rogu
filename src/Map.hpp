#ifndef MAP_HPP
#define MAP_HPP

struct Tile {
  bool canWalk; // can we walk throught this tile?

  Tile()
    : canWalk(true) {

  }
};

class Map {
public:
  const int width;
  const int height;

  Map(int width, int height);
  ~Map();

  bool isWall(int x, int y) const;
  void render() const;

protected:
  Tile *tiles;

  void setWall(int x, int y);
};

#endif //MAP_HPP
