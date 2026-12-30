/*
    KnokFighter, a simple fighting game
    Copyright (C) 2005  Richel Bilderbeek and Joost van den Bogaart

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
#ifndef FIGHTER_H
#define FIGHTER_H

#include <map>

#include <QImage>
#include <QPixmap>
#include <QPoint>
#include <QString>

/// The size of the arena in which the fight takes place, in pixels
constexpr int arena_width{800};
constexpr int arena_height{600};

/// The health of a fighter at the start
constexpr int max_health{1000};

/// The direction in which a fighter looks
enum class Direction { left, right };

/// What a fighter is doing
enum class Stance { stand, walk_1, walk_2, low_punch, high_punch, low_kick, high_kick };

/// The properties of a punch or kick
struct Strike
{
  /// The name of its sound, for example 'Joostslaatlaag'
  QString sound;

  /// The damage is the number of pixels that hit, divided by this value
  int damage_divider{1};

  /// How long it takes, in milliseconds
  int duration{0};

  /// How much lower the picture of the strike is, in pixels
  int extra_top{0};
};

/// All that differs between Joost and Richel
struct FighterType
{
  /// The name of the picture of each stance. Its '@' is 'Links' (left) or 'Rechts' (right)
  std::map<Stance, QString> pictures;

  /// The strikes
  std::map<Stance, Strike> strikes;

  /// How far the fighter walks in the second part of a step, in pixels
  int second_step{0};

  /// How far the fighter walks in the last part of a step, in pixels
  int third_step{0};
};

FighterType get_joost_type();
FighterType get_richel_type();

/// Get a picture from the resources, for example 'JoostStaatLinks'
QImage get_image(const QString& name);

/// Get a picture from the resources,
/// in which the color of the bottom-left pixel is made transparent
QPixmap get_transparent_pixmap(const QString& name);

/// Joost or Richel
class Fighter
{
public:
  explicit Fighter(const FighterType& type);

  Direction get_direction() const noexcept { return m_direction; }
  int get_health() const noexcept { return m_health; }
  const QPixmap& get_picture() const noexcept { return m_picture; }

  /// The name of the picture that is shown, for example 'JoostStaatLinks'
  const QString& get_picture_name() const noexcept { return m_picture_name; }

  /// The place of the top-left of the picture
  const QPoint& get_place() const noexcept { return m_place; }
  Stance get_stance() const noexcept { return m_stance; }

  /// How long the current stance takes, in milliseconds. Zero for standing
  int get_duration() const;

  /// Get healthy and stand in the arena, at the left when looking right and vice versa
  void start(const Direction direction);

  /// Look in that direction. The fighter must stand
  void turn(const Direction direction);

  /// Take a step in the direction the fighter looks at. The fighter must stand
  void walk();

  /// Punch or kick. The fighter must stand. Returns the name of its sound
  QString strike(const Stance stance);

  /// Hit the other fighter. Returns true if there is a hit, with 'place' being where.
  /// The red pixels of the shadow of a fighter hit the green pixels of the other
  bool hit(Fighter& other, QPoint& place) const;

  /// End the current stance, which must not be standing, for example to stand again after a punch
  void end_stance();

private:
  FighterType m_type;
  Direction m_direction{Direction::left};
  int m_health{max_health};
  QPixmap m_picture;
  QString m_picture_name;
  QPoint m_place;
  QImage m_shadow;
  Stance m_stance{Stance::stand};

  /// Move to the side, without leaving the arena
  void move(const int distance);
  void set_stance(const Stance stance);
};

#endif // FIGHTER_H
