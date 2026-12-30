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
#ifndef QTKNOKFIGHTERWIDGET_H
#define QTKNOKFIGHTERWIDGET_H

#include <map>
#include <vector>

#include <QPixmap>
#include <QPoint>
#include <QString>
#include <QTimer>
#include <QWidget>

#include "fighter.h"

class QPainter;
class QProgressBar;
class QSoundEffect;

/// The state of the game
enum class GameState { start_screen, fight, game_over };

/// The game
class QtKnokfighterWidget : public QWidget
{
  Q_OBJECT

public:
  explicit QtKnokfighterWidget(QWidget* parent = nullptr);

  const Fighter& get_joost() const noexcept { return m_joost; }
  const Fighter& get_richel() const noexcept { return m_richel; }

  /// The name of the last sound that was played, for example 'Joostslaatlaag'
  const QString& get_sound() const noexcept { return m_sound; }
  GameState get_state() const noexcept { return m_state; }

  /// The version of the game, for example '1.1'
  static QString get_version();

  /// Is the little cloud shown, that shows a hit?
  bool is_cloud_visible() const { return m_cloud_timer.isActive(); }

  /// Let the computer control Richel: he walks to Joost and looks at him.
  /// When Richel is there, the random number, from 0 to and including 5,
  /// determines his strike, if any
  void move_richel(const int random_number);

public slots:
  /// End what Joost does, after checking if he hits Richel
  void end_joost();

  /// End what Richel does, after checking if he hits Joost
  void end_richel();

  /// Hide the little cloud and check if a fighter is defeated
  void hide_cloud();

protected:
  void keyPressEvent(QKeyEvent* event) override;
  void mousePressEvent(QMouseEvent* event) override;
  void paintEvent(QPaintEvent* event) override;

private:
  GameState m_state{GameState::start_screen};
  Fighter m_joost;
  Fighter m_richel;

  QPixmap m_background;

  /// The pictures of the little cloud. Each time, a random one is shown
  std::vector<QPixmap> m_clouds;
  int m_cloud_index{0};
  QPoint m_cloud_place;
  QPixmap m_start_screen;

  QTimer m_cloud_timer{this};
  QTimer m_joost_timer{this};
  QTimer m_richel_timer{this};

  /// At each timeout, the computer moves Richel
  QTimer m_computer_timer{this};

  QProgressBar* m_joost_health_bar{nullptr};
  QProgressBar* m_richel_health_bar{nullptr};

  QString m_sound;

  /// Not used in the browser version
  std::map<QString, QSoundEffect*> m_sounds;

  void create_panels();

  void draw_fight(QPainter& painter) const;
  void draw_start_screen(QPainter& painter) const;

  /// End the fight and show the message. After that, go to the start screen
  void end_fight(const QString& message);

  /// Browser version only: give the keyboard focus to the game's web page element
  void focus_in_browser();

  /// Desktop versions only: load the sounds of the strikes of a fighter
  void load_sounds(const FighterType& type);

  /// Play a sound. Stops the sound being played
  void play_sound(const QString& name);

  /// Show a little cloud there, if there is none yet
  void show_cloud(const QPoint& place);
  void show_health();
  void start_fight();
};

#endif // QTKNOKFIGHTERWIDGET_H
