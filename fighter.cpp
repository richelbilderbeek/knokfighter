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
#include "fighter.h"

#include <algorithm>
#include <cassert>

#include <QBitmap>

namespace {

/// How far a fighter walks in the first part of a step, in pixels
constexpr int first_step{10};

/// How long each part of a step takes, in milliseconds
constexpr int step_duration{250};

void add_strike(
  FighterType& type,
  const Stance stance,
  const char* const sound,
  const int damage_divider,
  const int duration,
  const int extra_top
)
{
  Strike& strike{type.strikes[stance]};
  strike.sound = sound;
  strike.damage_divider = damage_divider;
  strike.duration = duration;
  strike.extra_top = extra_top;
}

} // namespace

FighterType get_joost_type()
{
  FighterType type;
  type.pictures[Stance::stand] = "JoostStaat@";
  type.pictures[Stance::walk_1] = "JoostLoopt@1";
  type.pictures[Stance::walk_2] = "JoostLoopt@2";
  type.pictures[Stance::low_punch] = "JoostSlaat@Laag";
  type.pictures[Stance::high_punch] = "JoostSlaat@1";
  type.pictures[Stance::low_kick] = "JoostSchoptSnel@";
  type.pictures[Stance::high_kick] = "JoostSchoptLangzaam@";
  add_strike(type, Stance::low_punch, "Joostslaatlaag", 55, 500, 0);
  add_strike(type, Stance::high_punch, "Joostslaathoog", 45, 500, 0);
  add_strike(type, Stance::low_kick, "Joostschoplaag", 40, 500, 30);
  add_strike(type, Stance::high_kick, "Joostschophoog", 30, 1500, -80);
  type.second_step = 15;
  type.third_step = 15;
  return type;
}

FighterType get_richel_type()
{
  FighterType type;
  type.pictures[Stance::stand] = "RichelStaat@";
  type.pictures[Stance::walk_1] = "RichelLoopt@1";
  type.pictures[Stance::walk_2] = "RichelLoopt@2";
  type.pictures[Stance::low_punch] = "RichelSlaatLaag@";
  type.pictures[Stance::high_punch] = "RichelSlaatHoog@";
  type.pictures[Stance::low_kick] = "RichelSchoptLaag@";
  type.pictures[Stance::high_kick] = "RichelSchoptHoog@";
  add_strike(type, Stance::low_punch, "Richelslaatlaag", 30, 500, 0);
  add_strike(type, Stance::high_punch, "Richelslaathoog", 30, 500, 0);
  add_strike(type, Stance::low_kick, "Richelschoptlaag", 40, 500, -80);
  add_strike(type, Stance::high_kick, "Richelschopthoog", 40, 500, 0);
  type.second_step = 20;
  type.third_step = 10;
  return type;
}

QImage get_image(const QString& name)
{
  const QImage image{QImage(":/images/" + name + ".png").convertToFormat(QImage::Format_RGB32)};
  assert(!image.isNull());
  return image;
}

QPixmap get_transparent_pixmap(const QString& name)
{
  const QImage image{get_image(name)};
  QPixmap pixmap{QPixmap::fromImage(image)};
  const QColor transparent_color{image.pixelColor(0, image.height() - 1)};
  pixmap.setMask(pixmap.createMaskFromColor(transparent_color, Qt::MaskInColor));
  return pixmap;
}

Fighter::Fighter(const FighterType& type)
  : m_type{type}
{
  set_stance(Stance::stand);
}

void Fighter::end_stance()
{
  const auto strike = m_type.strikes.find(m_stance);
  if (strike != m_type.strikes.end())
  {
    m_place.ry() -= strike->second.extra_top;
    set_stance(Stance::stand);
  }
  else if (m_stance == Stance::walk_1)
  {
    set_stance(Stance::walk_2);
    move(m_type.second_step);
  }
  else
  {
    assert(m_stance == Stance::walk_2);
    set_stance(Stance::stand);
    move(m_type.third_step);
  }
}

int Fighter::get_duration() const
{
  if (m_stance == Stance::stand) return 0;
  const auto strike = m_type.strikes.find(m_stance);
  if (strike == m_type.strikes.end()) return step_duration;
  return strike->second.duration;
}

bool Fighter::hit(Fighter& other, QPoint& place) const
{
  const auto strike = m_type.strikes.find(m_stance);
  if (strike == m_type.strikes.end()) return false;
  const QPoint offset{m_place - other.m_place};
  int n_pixels{0};
  for (int x = 0; x != m_shadow.width(); ++x)
  {
    for (int y = 0; y != m_shadow.height(); ++y)
    {
      if (m_shadow.pixel(x, y) != qRgb(255, 0, 0)) continue;
      const QPoint other_pixel{QPoint(x, y) + offset};
      if (!other.m_shadow.valid(other_pixel)) continue;
      if (other.m_shadow.pixel(other_pixel) != qRgb(0, 255, 0)) continue;
      if (n_pixels == 0) place = m_place + QPoint(x, y);
      ++n_pixels;
    }
  }
  other.m_health = std::max(0, other.m_health - (n_pixels / strike->second.damage_divider));
  return n_pixels > 0;
}

void Fighter::move(const int distance)
{
  const int x{m_place.x() + (m_direction == Direction::left ? -distance : distance)};
  m_place.setX(std::clamp(x, 0, arena_width - m_picture.width()));
}

void Fighter::set_stance(const Stance stance)
{
  m_stance = stance;
  m_picture_name = m_type.pictures.at(stance);
  m_picture_name.replace("@", m_direction == Direction::left ? "Links" : "Rechts");
  m_picture = get_transparent_pixmap(m_picture_name);
  m_shadow = get_image(m_picture_name + "Shadow");
}

void Fighter::start(const Direction direction)
{
  // The distance to the sides of the arena
  const int distance{20};
  m_direction = direction;
  m_health = max_health;
  set_stance(Stance::stand);
  m_place.setX(direction == Direction::right ? distance : arena_width - m_picture.width() - distance);
  m_place.setY(arena_height - m_picture.height() - distance);
}

QString Fighter::strike(const Stance stance)
{
  assert(m_stance == Stance::stand);
  const Strike& strike{m_type.strikes.at(stance)};
  set_stance(stance);
  m_place.ry() += strike.extra_top;
  return strike.sound;
}

void Fighter::turn(const Direction direction)
{
  assert(m_stance == Stance::stand);
  m_direction = direction;
  set_stance(Stance::stand);
}

void Fighter::walk()
{
  assert(m_stance == Stance::stand);
  set_stance(Stance::walk_1);
  move(first_step);
}
