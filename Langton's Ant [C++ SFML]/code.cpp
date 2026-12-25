#include <bits/stdc++.h>

#include <SFML/Graphics.hpp>
#define DEBUG if (0)

const int kWidth = 800, kHeight = 800;

const int kRainbowCount = 7;
const std::array<sf::Color, kRainbowCount> kRainbowColors = {
    sf::Color(148, 0, 211),  // magenta
    sf::Color(75, 0, 130),   // purple
    sf::Color(0, 0, 255),    // blue
    sf::Color(0, 255, 0),    // green
    sf::Color(255, 255, 0),  // yellow
    sf::Color(255, 127, 0),  // orange
    sf::Color(255, 0, 0),    // red
};
sf::Color GetRainbowGradient(const float t) {
  const int size = kRainbowCount - 1;
  const int lo = std::floor(size * t), hi = std::ceil(size * t);
  assert(lo >= 0 && lo < kRainbowCount);
  assert(hi >= 0 && hi < kRainbowCount);
  const float ratio = (t * size) - lo;
  assert(ratio >= 0 && ratio <= 1);
  const auto loc = kRainbowColors[lo], hic = kRainbowColors[hi];
  const auto result =
      sf::Color(loc.r + std::round(ratio * ((int)hic.r - loc.r)),
                loc.g + std::round(ratio * ((int)hic.g - loc.g)),
                loc.b + std::round(ratio * ((int)hic.b - loc.b)));
  return result;
}

const std::string kDirections = "URDL";
const int kDirectionsCount = 4;
const std::array<int, kDirectionsCount> kDi = {-1, 0, 1, 0};
const std::array<int, kDirectionsCount> kDj = {0, 1, 0, -1};

const std::string kAntScheme = "RLRLRLLRR";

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
    const char next_move = kAntScheme[it->second];
    switch (next_move) {
      case 'R':
        ++dir;
        if (dir >= kDirectionsCount) dir = 0;
        break;
      case 'L':
      default:
        --dir;
        if (dir < 0) dir = kDirectionsCount - 1;
        break;
    }
    ++(it->second);
    if (it->second == (int)kAntScheme.size()) {
      it->second = 0;
    }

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
    const float prvx = (prvj - loj + 0.5) * width,
                prvy = (prvi - loi + 0.5) * height;
    triangle.setPosition({prvx, prvy});
    auto transparent_green = sf::Color::Green;
    transparent_green.a = 127;
    triangle.setFillColor(transparent_green);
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
      sf::RectangleShape rect;
      rect.setOutlineColor(sf::Color::Black);
      rect.setOutlineThickness(width * 0.05);
      const float x = (j - loj) * width, y = (i - loi) * height;
      rect.setSize({width, height});
      rect.setPosition({x, y});
      const auto it = grid.find({i, j});
      const int cnt = it == grid.end() ? -1 : it->second;
      const float t = (float)cnt / (kAntScheme.size() - 1);
      const auto color = cnt == -1 ? sf::Color::Black : GetRainbowGradient(t);
      // rect.setFillColor(cnt & 1 ? sf::Color::White : sf::Color::Black);
      rect.setFillColor(color);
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
    for (int i = 0; i < 10000; ++i) {
      Update();
    }

    window.display();
  }

  // for (float t = 0; t <= 1; t += 0.01) {
  //   const auto a = GetRainbowGradient(t);
  //   std::println("{} | {} {} {}", t, a.r, a.g, a.b);
  // }

  return 0;
}
