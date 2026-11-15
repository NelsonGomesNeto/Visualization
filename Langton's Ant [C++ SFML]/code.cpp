#include <bits/stdc++.h>

#include <SFML/Graphics.hpp>
#define DEBUG if (0)

const int kWidth = 800, kHeight = 800;

const std::string kDirections = "URDL";
const int kDirectionsCount = 4;
const std::array<int, kDirectionsCount> kDi = {-1, 0, 1, 0};
const std::array<int, kDirectionsCount> kDj = {0, 1, 0, -1};

std::map<std::pair<int, int>, int> grid;
int loi = 0, loj = 0, hii = 0, hij = 0;
struct Ant {
  int iterations = 0;
  int i = 0, j = 0, dir = 0;
  int prvi = 0, prvj = 0, prvdir = 0;
  void Update() {
    prvi = i, prvj = j;
    prvdir = dir;

    auto it = grid.try_emplace({i, j}, 0).first;
    if (~(it->second) & 1) {
      // off -> on
      ++dir;
      if (dir >= kDirectionsCount) dir = 0;
    } else {
      // on -> off
      --dir;
      if (dir < 0) dir = kDirectionsCount - 1;
    }
    ++(it->second);

    i += kDi[dir], j += kDj[dir];
    loi = std::min(loi, i), loj = std::min(loj, j);
    hii = std::max(hii, i), hij = std::max(hij, j);
    ++iterations;
  }
  void Draw(const float width, const float height,
            sf::RenderWindow& window) const {
    const float size = std::min(width, height) * 0.25;
    sf::CircleShape triangle;
    triangle.setRadius(size);
    triangle.setPointCount(3);
    triangle.setOrigin(triangle.getGeometricCenter());
    triangle.setRotation(sf::degrees(90 * dir));
    const float x = (j - loj + 0.5) * width, y = (i - loi + 0.5) * height;
    DEBUG std::println("\t{} {}", x, y);
    triangle.setPosition({x, y});
    triangle.setFillColor(sf::Color::Green);
    window.draw(triangle);
    std::println("ant: {} {} | {}", i, j, kDirections[dir]);
    std::println("iterations: {}", iterations);

    // prv position
    if (iterations == 0) return;
    triangle.setRotation(sf::degrees(90 * prvdir));
    const float prvx = (prvj - loj + 0.5) * width, prvy = (prvi - loi + 0.5) * height;
    triangle.setPosition({prvx, prvy});
    triangle.setFillColor(sf::Color::Cyan);
    window.draw(triangle);
  }
};
Ant ant;

void Draw(sf::RenderWindow& window) {
  std::println("{}", std::string(80, '-'));
  const int columns = hij - loj + 1;
  const float width = (float)kWidth / columns;
  const int rows = hii - loi + 1;
  const float height = (float)kHeight / rows;
  std::println("n x m | {} {}", rows, columns);
  std::println("top left   : {} {}", loi, loj);
  std::println("botom right: {} {}", hii, hij);
  for (int i = loi; i <= hii; ++i) {
    for (int j = loj; j <= hij; ++j) {
      const auto it = grid.find({i, j});
      const int cnt = it == grid.end() ? 0 : it->second;
      const float x = (j - loj) * width, y = (i - loi) * height;
      sf::RectangleShape rect;
      rect.setSize({width, height});
      rect.setPosition({x, y});
      rect.setOutlineColor(sf::Color::Blue);
      rect.setOutlineThickness(width * 0.05);
      rect.setFillColor(cnt & 1 ? sf::Color::White : sf::Color::Black);
      window.draw(rect);
    }
  }
  ant.Draw(width, height, window);
}
void Update() { ant.Update(); }

int main() {
  sf::RenderWindow window(sf::VideoMode({kWidth, kHeight}), "Langton's Ant");
  window.setFramerateLimit(100);
  std::println("width x height | {} x {}", kWidth, kHeight);

  grid.clear();
  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
    }
    window.clear(sf::Color::Black);

    Draw(window);
    Update();

    window.display();
  }

  return 0;
}
