#ifndef MAP_HPP
#define MAP_HPP

struct Tile {
  bool canWalk; // can we walk through this tile?

  Tile()
    : canWalk(false)
  {
  }
};

class Map {
public:
  const int width;
  const int height;

  Map(int width, int height);
  ~Map();

  [[nodiscard]] bool isWall(int x, int y) const;
  void render() const;

protected:
  Tile *tiles;
  friend class BspListener;

  void dig(int x1, int y1, int x2, int y2) const;
  void createRoom(bool first, int x1, int y1, int x2, int y2) const;
  void setWall(int x, int y) const;
};

#endif //MAP_HPP
