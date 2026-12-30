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
#include "qtknokfighterwidget.h"

#include <memory>

#include <QFrame>
#include <QKeyEvent>
#include <QLabel>
#include <QMessageBox>
#include <QPainter>
#include <QProgressBar>
#include <QRandomGenerator>
#ifdef Q_OS_WASM
// Qt Multimedia is not available for WebAssembly:
// the browser version plays the sounds with the browser's Audio objects
#include <emscripten/em_js.h>
#include <emscripten/val.h>

// In the browser version, the keys only arrive if the window's focus helper
// element has the browser's focus. Qt does not always give it the focus
// (e.g. at startup, or after clicking on an already active window),
// so do so here, also after each click. This uses the web page structure of Qt 6.11
EM_JS(void, knokfighter_focus_in_browser, (), {
  function focusGame() {
    var container = document.getElementById('qt-shadow-container');
    if (!container || !container.shadowRoot) return;
    var helper = container.shadowRoot.querySelector('.qt-window-focus-helper');
    if (helper) helper.focus();
  }
  if (!window.knokfighterFocusListener) {
    window.knokfighterFocusListener = true;
    document.addEventListener('click', focusGame);
  }
  focusGame();
});
#else
#include <QSoundEffect>
#endif
#include <QUrl>

namespace {

/// The green of the start screen
const QColor green(0, 255, 0);

/// Create a panel, with a raised border
QFrame* create_panel(QWidget* const parent, const QRect& geometry, const QColor& color)
{
  QFrame* const panel{std::make_unique<QFrame>(parent).release()};
  panel->setGeometry(geometry);
  panel->setFrameStyle(QFrame::Panel | QFrame::Raised);
  panel->setAutoFillBackground(true);
  QPalette palette{panel->palette()};
  palette.setColor(QPalette::Window, color);
  palette.setColor(QPalette::WindowText, Qt::black);
  panel->setPalette(palette);
  return panel;
}

/// Create the name and health bar of a fighter
QProgressBar* create_health_bar(QWidget* const panel, const QString& name, const int y)
{
  QLabel* const label{std::make_unique<QLabel>(name, panel).release()};
  QFont font{label->font()};
  font.setPixelSize(16);
  font.setBold(true);
  label->setFont(font);
  label->adjustSize();
  label->move(8, y + 8 - (label->height() / 2));
  QProgressBar* const bar{std::make_unique<QProgressBar>(panel).release()};
  bar->setGeometry(64, y, 729, 17);
  bar->setRange(0, max_health);
  bar->setValue(max_health);
  bar->setTextVisible(false);
  bar->setFocusPolicy(Qt::NoFocus);
  bar->setObjectName(name);
  return bar;
}

} // namespace

QtKnokfighterWidget::QtKnokfighterWidget(QWidget* parent)
  : QWidget(parent),
    m_joost{get_joost_type()},
    m_richel{get_richel_type()},
    m_background{QPixmap::fromImage(get_image("Background"))},
    m_start_screen{QPixmap::fromImage(get_image("Startscherm"))}
{
  setWindowTitle("KnokFighter");
  setFixedSize(852, 658);
  setFocusPolicy(Qt::StrongFocus);
  QPalette black_palette{palette()};
  black_palette.setColor(QPalette::Window, Qt::black);
  setPalette(black_palette);
  setAutoFillBackground(true);
#ifndef Q_OS_WASM
  load_sounds(get_joost_type());
  load_sounds(get_richel_type());
#endif
  for (const char* const name: { "Wolk1", "Wolk2", "Wolk3" }) m_clouds.push_back(get_transparent_pixmap(name));
  create_panels();

  for (QTimer* const timer: { &m_cloud_timer, &m_joost_timer, &m_richel_timer }) timer->setSingleShot(true);
  for (QTimer* const timer: { &m_cloud_timer, &m_computer_timer, &m_joost_timer, &m_richel_timer }) timer->setObjectName("game_timer");
  m_cloud_timer.setInterval(350);
  m_computer_timer.setInterval(800);
  connect(&m_cloud_timer, &QTimer::timeout, this, &QtKnokfighterWidget::hide_cloud);
  connect(&m_joost_timer, &QTimer::timeout, this, &QtKnokfighterWidget::end_joost);
  connect(&m_richel_timer, &QTimer::timeout, this, &QtKnokfighterWidget::end_richel);
  connect(&m_computer_timer, &QTimer::timeout, this, [this]() { move_richel(QRandomGenerator::global()->bounded(6)); });
  QTimer::singleShot(100, this, &QtKnokfighterWidget::focus_in_browser);
}

void QtKnokfighterWidget::create_panels()
{
  QFrame* const health_panel{create_panel(this, QRect(3, 604, 798, 49), QColor(192, 192, 192))};
  m_richel_health_bar = create_health_bar(health_panel, "Richel", 4);
  m_joost_health_bar = create_health_bar(health_panel, "Joost", 27);

  // The vertical title
  QFrame* const title_panel{create_panel(this, QRect(804, 3, 43, 646), QColor(0, 128, 128))};
  QLabel* const title{std::make_unique<QLabel>(title_panel).release()};
  title->setPixmap(QPixmap::fromImage(get_image("Knokfighter")));
  title->adjustSize();
  title->move(5, 5);
}

void QtKnokfighterWidget::draw_fight(QPainter& painter) const
{
  painter.setClipRect(0, 0, arena_width, arena_height);
  painter.drawPixmap(0, 0, m_background);
  painter.drawPixmap(m_richel.get_place(), m_richel.get_picture());
  painter.drawPixmap(m_joost.get_place(), m_joost.get_picture());
  if (is_cloud_visible()) painter.drawPixmap(m_cloud_place, m_clouds[m_cloud_index]);
}

void QtKnokfighterWidget::draw_start_screen(QPainter& painter) const
{
  painter.drawPixmap(0, 0, m_start_screen);
  QFont font{painter.font()};
  font.setFamily("monospace");
  font.setStyleHint(QFont::Monospace);
  font.setPixelSize(20);
  font.setBold(true);
  painter.setFont(font);
  painter.setPen(green);
  painter.drawText(QRect(0, 480, arena_width, 120), Qt::AlignCenter,
    "Joost: arrow keys to walk, Q and A to punch, W and S to kick\n\nPress any key to start"
  );
  painter.setPen(Qt::darkGreen);
  painter.drawText(QRect(0, 0, arena_width, 30), Qt::AlignRight, "v" + get_version());
}

void QtKnokfighterWidget::end_fight(const QString& message)
{
  m_state = GameState::game_over;
  for (QTimer* const timer: { &m_computer_timer, &m_joost_timer, &m_richel_timer }) timer->stop();
  // Not QMessageBox::information, as a blocking dialog
  // does not work in the browser version
  QMessageBox* const box{std::make_unique<QMessageBox>(QMessageBox::Information, windowTitle(), message, QMessageBox::Ok, this).release()};
  box->setAttribute(Qt::WA_DeleteOnClose);
  connect(box, &QMessageBox::finished, this, [this]()
  {
    m_state = GameState::start_screen;
    update();
    focus_in_browser();
  });
  box->open();
}

void QtKnokfighterWidget::end_joost()
{
  QPoint place;
  if (m_joost.hit(m_richel, place)) show_cloud(place);
  m_joost.end_stance();
  if (m_joost.get_duration() > 0) m_joost_timer.start(m_joost.get_duration());
  show_health();
}

void QtKnokfighterWidget::end_richel()
{
  QPoint place;
  if (m_richel.hit(m_joost, place)) show_cloud(place);
  m_richel.end_stance();
  if (m_richel.get_duration() > 0) m_richel_timer.start(m_richel.get_duration());
  show_health();
}

void QtKnokfighterWidget::focus_in_browser()
{
#ifdef Q_OS_WASM
  knokfighter_focus_in_browser();
#endif
}

QString QtKnokfighterWidget::get_version()
{
  return "1.1";
}

void QtKnokfighterWidget::hide_cloud()
{
  m_cloud_timer.stop();
  update();
  if (m_richel.get_health() == 0) end_fight("Richel is dead! Evil is defeated!");
  else if (m_joost.get_health() == 0) end_fight("Joost is defeated! All hope for mankind is lost!");
}

void QtKnokfighterWidget::keyPressEvent(QKeyEvent* event)
{
  if (m_state == GameState::start_screen)
  {
    start_fight();
    return;
  }
  // What Joost is doing continues. After the fight, only the message can be closed
  if (m_joost.get_stance() != Stance::stand || m_state == GameState::game_over) return;
  const int key{event->key()};
  if (key == Qt::Key_Left || key == Qt::Key_Right)
  {
    const Direction direction{key == Qt::Key_Left ? Direction::left : Direction::right};
    if (m_joost.get_direction() == direction) m_joost.walk();
    else m_joost.turn(direction);
  }
  else if (key == Qt::Key_Q) play_sound(m_joost.strike(Stance::high_punch));
  else if (key == Qt::Key_A) play_sound(m_joost.strike(Stance::low_punch));
  else if (key == Qt::Key_W) play_sound(m_joost.strike(Stance::high_kick));
  else if (key == Qt::Key_S) play_sound(m_joost.strike(Stance::low_kick));
  if (m_joost.get_duration() > 0) m_joost_timer.start(m_joost.get_duration());
  update();
}

#ifndef Q_OS_WASM
void QtKnokfighterWidget::load_sounds(const FighterType& type)
{
  for (const auto& strike: type.strikes)
  {
    const QString name{strike.second.sound};
    QSoundEffect* const sound{std::make_unique<QSoundEffect>(this).release()};
    sound->setSource(QUrl("qrc:/sounds/" + name + ".wav"));
    m_sounds[name] = sound;
  }
}
#endif

void QtKnokfighterWidget::mousePressEvent(QMouseEvent*)
{
  if (m_state == GameState::start_screen) start_fight();
}

void QtKnokfighterWidget::move_richel(const int random_number)
{
  if (m_richel.get_stance() != Stance::stand) return;
  // How far Joost is to the right of Richel
  const int distance{m_joost.get_place().x() - m_richel.get_place().x()};
  const bool is_looking_left{m_richel.get_direction() == Direction::left};
  if (distance > 0 && is_looking_left) m_richel.turn(Direction::right);
  else if (distance < 0 && !is_looking_left) m_richel.turn(Direction::left);
  else if (qAbs(distance) > 100) m_richel.walk();
  else if (random_number == 1) play_sound(m_richel.strike(Stance::low_punch));
  else if (random_number == 2) play_sound(m_richel.strike(Stance::high_punch));
  else if (random_number == 3) play_sound(m_richel.strike(Stance::low_kick));
  else if (random_number == 4) play_sound(m_richel.strike(Stance::high_kick));
  if (m_richel.get_duration() > 0) m_richel_timer.start(m_richel.get_duration());
  update();
}

void QtKnokfighterWidget::paintEvent(QPaintEvent*)
{
  QPainter painter(this);
  if (m_state == GameState::start_screen) draw_start_screen(painter);
  else draw_fight(painter);
}

void QtKnokfighterWidget::play_sound(const QString& name)
{
#ifdef Q_OS_WASM
  // The .wav files are in the 'sounds' folder next to the web page
  using emscripten::val;
  static val playing_sound = val::null();
  if (!playing_sound.isNull()) playing_sound.call<void>("pause");
  playing_sound = val::global("Audio").new_(val(("sounds/" + name + ".wav").toStdString()));
  playing_sound.call<val>("play");
#else
  for (const auto& sound: m_sounds) sound.second->stop();
  m_sounds.at(name)->play();
#endif
  m_sound = name;
}

void QtKnokfighterWidget::show_cloud(const QPoint& place)
{
  if (is_cloud_visible()) return;
  m_cloud_place = place + QPoint(10, 10);
  m_cloud_index = QRandomGenerator::global()->bounded(3);
  m_cloud_timer.start();
}

void QtKnokfighterWidget::show_health()
{
  m_joost_health_bar->setValue(m_joost.get_health());
  m_richel_health_bar->setValue(m_richel.get_health());
  update();
}

void QtKnokfighterWidget::start_fight()
{
  m_state = GameState::fight;
  m_joost.start(Direction::left);
  m_richel.start(Direction::right);
  m_computer_timer.start();
  show_health();
}
