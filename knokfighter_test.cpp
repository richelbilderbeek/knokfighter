// The test of each requirement of KnokFighter, see docs/requirements.md
#include <QtTest>

#include <algorithm>
#include <map>
#include <set>
#include <vector>

#include <QAbstractButton>
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QMessageBox>
#include <QProgressBar>
#include <QRegularExpression>
#include <QStringList>

#include "fighter.h"
#include "qtknokfighterwidget.h"

namespace {

/// Read a file in the repository, found from the current folder
QByteArray read_bytes(const QString& filename)
{
  QDir folder{QDir::current()};
  while (!folder.exists("docs/requirements.md"))
  {
    if (!folder.cdUp()) throw std::runtime_error("Run in the repository");
  }
  QFile file{folder.filePath(filename)};
  if (!file.open(QIODevice::ReadOnly))
  {
    throw std::runtime_error("Cannot read " + filename.toStdString());
  }
  return file.readAll();
}

/// Read a text file in the repository
QString read(const QString& filename) { return QString::fromUtf8(read_bytes(filename)); }

/// A row in a table of requirements
struct requirement
{
  QString id;
  QString text;
  QString status;
  QString proof;
};

QList<requirement> read_requirements()
{
  QList<requirement> requirements;
  const QRegularExpression row(R"(^\| (R\d\S*) \| (.*) \| ([^|]*) \| ([^|]*) \|$)");
  for (const QString& line: read("docs/requirements.md").split('\n'))
  {
    const auto match = row.match(line);
    if (match.hasMatch())
    {
      requirements.push_back(
        {match.captured(1), match.captured(2), match.captured(3), match.captured(4)}
      );
    }
  }
  return requirements;
}

/// All first captures of a regular expression in a text
QStringList find_all(const QString& text, const QString& pattern)
{
  QStringList found;
  const QRegularExpression regex(pattern, QRegularExpression::MultilineOption);
  for (const auto& match: regex.globalMatch(text)) found << match.captured(1);
  return found;
}

/// The section headings, without '## '
QStringList read_headings()
{
  return find_all(read("docs/requirements.md"), "^## (.*)$");
}

/// The requirements that cannot be tested by code, for example because these are
/// a matter of taste. These have another kind of proof, such as a closed GitHub issue
const std::set<QString> untestable_requirements{"R2.4"};

/// Where a requirement is tested, as 'filename#Lline'
std::multimap<QString, QString> find_requirement_tests()
{
  std::multimap<QString, QString> tests;
  const QRegularExpression documentation(R"(^ */// Tests (R[\d.]*\d): )");
  const QStringList lines{read("knokfighter_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "knokfighter_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

/// A game in which time stands still: only the tests let something happen
class Game : public QtKnokfighterWidget
{
public:
  Game()
  {
    stop_timers();
  }

  void press(const Qt::Key key)
  {
    QTest::keyClick(this, key);
    stop_timers();
  }

  /// Press a key and let Joost finish what he does
  void press_and_finish(const Qt::Key key)
  {
    press(key);
    while (get_joost().get_stance() != Stance::stand) end_joost();
    stop_timers();
  }

  void start()
  {
    press(Qt::Key_Space);
  }

  /// Let Richel finish what he does
  void finish_richel()
  {
    while (get_richel().get_stance() != Stance::stand) end_richel();
    stop_timers();
  }

  /// How far Joost is to the right of Richel
  int get_distance() const { return get_joost().get_place().x() - get_richel().get_place().x(); }

  /// Let Joost walk until he is this close to Richel, or closer
  void approach(const int distance)
  {
    while (get_distance() > distance) press_and_finish(Qt::Key_Left);
  }

  const QProgressBar& get_health_bar(const QString& name) const { return *findChild<QProgressBar*>(name); }

  /// The message that is shown, if any
  QMessageBox* get_message() const { return findChild<QMessageBox*>(); }

  QImage get_screenshot() { return grab().toImage().convertToFormat(QImage::Format_RGB32); }

private:
  void stop_timers()
  {
    for (QTimer* const timer: findChildren<QTimer*>("game_timer")) timer->stop();
  }
};

/// The keys of the strikes
const std::map<Stance, Qt::Key> strike_keys{
  {Stance::high_punch, Qt::Key_Q},
  {Stance::low_punch, Qt::Key_A},
  {Stance::high_kick, Qt::Key_W},
  {Stance::low_kick, Qt::Key_S}
};

/// Is a picture visible at that place?
bool has_picture(const QImage& screenshot, const QString& name, const QPoint& place)
{
  const QImage picture{get_image(name)};
  const QRgb transparent{picture.pixel(0, picture.height() - 1)};
  for (int y = 0; y != picture.height(); ++y)
  {
    for (int x = 0; x != picture.width(); ++x)
    {
      if (picture.pixel(x, y) != transparent && screenshot.pixel(place + QPoint(x, y)) != picture.pixel(x, y)) return false;
    }
  }
  return true;
}

/// Count the pixels of a color
int count_pixels(const QImage& picture, const QRgb color)
{
  int n{0};
  for (int y = 0; y != picture.height(); ++y)
  {
    for (int x = 0; x != picture.width(); ++x) if (picture.pixel(x, y) == color) ++n;
  }
  return n;
}

} // namespace

class knokfighter_test : public QObject
{
  Q_OBJECT

private slots:

  /// Tests R1.1: All requirements are kept in `docs/requirements.md`, in a table for each section
  void requirements_are_in_a_table_per_section()
  {
    QVERIFY(!read_requirements().isEmpty());
    const QStringList tables{find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)")};
    QCOMPARE(tables.size(), read_headings().size());
  }

  /// Tests R1.1.1: A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof'
  void requirements_tables_have_the_same_columns()
  {
    for (const QString& header: find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)"))
    {
      QCOMPARE(header, QString("| ID | Requirement | Status | Proof |"));
    }
  }

  /// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
  void requirements_have_a_valid_status()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.status == "To do", qPrintable(r.id));
    }
  }

  /// Tests R1.1.3: The proof is a test, a screenshot or a GitHub issue
  void requirements_have_valid_proof()
  {
    const QRegularExpression valid(
      R"(^(https://github\.com/richelbilderbeek/knokfighter/(blob/main/knokfighter_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
    );
    for (const requirement& r: read_requirements())
    {
      const QStringList links{find_all(r.proof, R"(\[\d+\]\(([^)]*)\))")};
      QVERIFY2(!links.isEmpty(), qPrintable(r.id));
      for (const QString& link: links) QVERIFY2(valid.match(link).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.1.4: The pieces of proof are numbered, e.g. '1, 2, 3'
  void requirements_proof_is_numbered()
  {
    for (const requirement& r: read_requirements())
    {
      const QStringList numbers{find_all(r.proof, R"(\[([^\]]*)\])")};
      for (int i = 0; i != numbers.size(); ++i)
      {
        QVERIFY2(numbers[i] == QString::number(i + 1), qPrintable(r.id));
      }
    }
  }

  /// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
  void requirements_to_do_have_an_issue()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.proof.contains("/issues/"), qPrintable(r.id));
    }
  }

  /// Tests R1.2: Each requirement has a number, `Ra.b` or `Ra.b.c`
  void requirements_have_a_number()
  {
    const QRegularExpression number(R"(^R\d+\.\d+(\.\d+)?$)");
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(number.match(r.id).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.2.1: Each requirement that is done, and can be tested by code, is tested by one test
  void requirements_are_tested_by_one_test()
  {
    const auto tests = find_requirement_tests();
    std::set<QString> ids;
    for (const requirement& r: read_requirements())
    {
      ids.insert(r.id);
      if (r.status != "Done") continue;
      const std::size_t n_tests{untestable_requirements.count(r.id) ? 0u : 1u};
      QVERIFY2(tests.count(r.id) == n_tests, qPrintable(r.id));
    }
    for (const auto& test: tests) QVERIFY2(ids.count(test.first) == 1, qPrintable(test.first));
  }

  /// Tests R1.3: The sections, requirements and their parts are numbered successively
  void requirements_are_numbered_successively()
  {
    int section{0};
    int place{0};
    int part{0};
    for (const QString& line: read("docs/requirements.md").split('\n'))
    {
      if (line.startsWith("## "))
      {
        ++section;
        place = 0;
        QVERIFY2(line.startsWith(QString("## %1. ").arg(section)), qPrintable(line));
      }
      const QStringList ids{find_all(line, R"(^\| (R\d\S*) \|)")};
      if (ids.isEmpty()) continue;
      const bool is_part{ids[0].count('.') == 2};
      part = is_part ? part + 1 : 0;
      if (!is_part) ++place;
      QString expected{QString("R%1.%2").arg(section).arg(place)};
      if (is_part) expected += QString(".%1").arg(part);
      QCOMPARE(ids[0], expected);
    }
  }

  /// Tests R1.4: When a requirement mentions another section, it links to that section
  void requirements_link_to_other_sections()
  {
    QStringList anchors;
    for (const QString& heading: read_headings())
    {
      anchors << heading.toLower().remove(QRegularExpression("[^a-z0-9 ]")).replace(' ', '-');
    }
    // The names of sections, with the number of that section
    const std::map<QString, QString> names{{"the screen", "R4."}, {"the website", "R8."}};
    for (const requirement& r: read_requirements())
    {
      for (const QString& anchor: find_all(r.text, R"(\]\(#([^)]*)\))"))
      {
        QVERIFY2(anchors.contains(anchor), qPrintable(r.id + ": " + anchor));
      }
      QString without_links{r.text.toLower()};
      without_links.remove(QRegularExpression(R"(\[[^\]]*\]\(#[^)]*\))"));
      for (const auto& name: names)
      {
        if (r.id.startsWith(name.second)) continue;
        QVERIFY2(!without_links.contains(name.first), qPrintable(r.id + ": " + name.first));
      }
    }
  }

  /// Tests R2.1: KnokFighter is a fighting game with photorealistic graphics: a Double Dragon clone
  void game_is_a_double_dragon_clone()
  {
    QVERIFY(read("docs/README.md").contains("KnokFighter is a Double Dragon clone with photorealistic graphics"));
  }

  /// Tests R2.2: The goal is to defeat Richel. The player controls Joost, the computer controls Richel
  void player_controls_joost()
  {
    QtKnokfighterWidget game;
    QTest::keyClick(&game, Qt::Key_Space);
    const QPoint joost_place{game.get_joost().get_place()};
    const QPoint richel_place{game.get_richel().get_place()};
    // The computer moves Richel, without the player doing something
    QTRY_VERIFY(game.get_richel().get_place() != richel_place);
    QCOMPARE(game.get_joost().get_place(), joost_place);
    // The player moves Joost
    QTest::keyClick(&game, Qt::Key_Left);
    QVERIFY(game.get_joost().get_place() != joost_place);
    // A step ends by itself
    QTRY_COMPARE(game.get_joost().get_stance(), Stance::stand);
    QTRY_COMPARE(game.get_richel().get_stance(), Stance::stand);
    QVERIFY(read("docs/play.md").contains("You are Joost. Defeat Richel!"));
  }

  /// Tests R2.3: The game is played with the keyboard
  void game_is_played_with_the_keyboard()
  {
    for (const auto& strike_key: strike_keys)
    {
      Game game;
      game.start();
      game.press(strike_key.second);
      QCOMPARE(game.get_joost().get_stance(), strike_key.first);
    }
    Game game;
    game.start();
    const int x{game.get_joost().get_place().x()};
    game.press_and_finish(Qt::Key_Left);
    QVERIFY(game.get_joost().get_place().x() < x);
    game.press_and_finish(Qt::Key_Right);
    game.press_and_finish(Qt::Key_Right);
    QCOMPARE(game.get_joost().get_place().x(), x);
    // Other keys and the mouse do nothing
    game.press(Qt::Key_X);
    QTest::mouseClick(&game, Qt::LeftButton);
    QCOMPARE(game.get_joost().get_stance(), Stance::stand);
  }

  /// Tests R2.5: The fighters are the makers of the game. They made the photos and the recordings themselves
  void makers_made_the_photos_and_recordings()
  {
    const QString faq{read("docs/faq.md")};
    QVERIFY(faq.contains("## Who made the photos and recordings?"));
    QVERIFY(faq.contains("Richèl Bilderbeek and Joost van den Bogaart made these themselves"));
    QVERIFY(faq.contains("Windows version and the Debian package"));
    QVERIFY(read("debian/copyright").contains("Richèl Bilderbeek and Joost van den Bogaart"));
  }

  /// Tests R3.1: A fight starts with Richel at the left and Joost at the right, with 1000 health points each
  void fight_starts_with_two_healthy_fighters()
  {
    Game game;
    game.start();
    QCOMPARE(game.get_joost().get_health(), 1000);
    QCOMPARE(game.get_richel().get_health(), 1000);
    QCOMPARE(game.get_joost().get_direction(), Direction::left);
    QCOMPARE(game.get_richel().get_direction(), Direction::right);
    // They are 20 pixels from the sides
    QCOMPARE(game.get_richel().get_place().x(), 20);
    QCOMPARE(game.get_joost().get_place().x() + game.get_joost().get_picture().width(), 780);
  }

  /// Tests R3.2: An arrow key lets Joost look in that direction. If he does so already, he takes a step
  void joost_turns_and_walks()
  {
    Game game;
    game.start();
    const QPoint place{game.get_joost().get_place()};
    game.press(Qt::Key_Right);
    QCOMPARE(game.get_joost().get_direction(), Direction::right);
    QCOMPARE(game.get_joost().get_place(), place);
    // A step has three parts
    game.press(Qt::Key_Left);
    game.press(Qt::Key_Left);
    QCOMPARE(game.get_joost().get_place(), place - QPoint(10, 0));
    game.end_joost();
    QCOMPARE(game.get_joost().get_place(), place - QPoint(25, 0));
    game.end_joost();
    QCOMPARE(game.get_joost().get_place(), place - QPoint(40, 0));
    // Joost cannot leave the arena
    for (int i = 0; i != 30; ++i) game.press_and_finish(Qt::Key_Left);
    QCOMPARE(game.get_joost().get_place().x(), 0);
    for (int i = 0; i != 30; ++i) game.press_and_finish(Qt::Key_Right);
    QCOMPARE(game.get_joost().get_place().x() + game.get_joost().get_picture().width(), 800);
  }

  /// Tests R3.3: A fighter that walks, punches or kicks, must finish this before doing something else
  void fighters_must_finish()
  {
    for (const Qt::Key key: { Qt::Key_Left, Qt::Key_Q, Qt::Key_A, Qt::Key_W, Qt::Key_S })
    {
      Game game;
      game.start();
      game.press(key);
      const Stance stance{game.get_joost().get_stance()};
      QVERIFY(stance != Stance::stand);
      for (const Qt::Key other_key: { Qt::Key_Left, Qt::Key_Right, Qt::Key_Q, Qt::Key_A, Qt::Key_W, Qt::Key_S }) game.press(other_key);
      QCOMPARE(game.get_joost().get_stance(), stance);
      QCOMPARE(game.get_joost().get_direction(), Direction::left);
    }
    Game game;
    game.start();
    game.move_richel(0);
    const QPoint place{game.get_richel().get_place()};
    game.move_richel(0);
    QCOMPARE(game.get_richel().get_place(), place);
  }

  /// Tests R3.4: A punch or kick hits when, at its end, the fist or foot is on the body of the other
  void strikes_hit()
  {
    Game game;
    game.start();
    // Joost is far away
    game.press_and_finish(Qt::Key_S);
    QCOMPARE(game.get_richel().get_health(), 1000);
    // Joost is near: he only hits at the end of his kick
    game.approach(60);
    game.press(Qt::Key_S);
    QCOMPARE(game.get_richel().get_health(), 1000);
    game.end_joost();
    const int small_damage{1000 - game.get_richel().get_health()};
    QVERIFY(small_damage > 0);
    // Joost is nearer: a bigger part of his foot hits
    game.approach(20);
    const int health{game.get_richel().get_health()};
    game.press_and_finish(Qt::Key_S);
    QVERIFY(health - game.get_richel().get_health() > small_damage);
    // Hitting does not hurt Joost. Richel's strikes do
    QCOMPARE(game.get_joost().get_health(), 1000);
    game.move_richel(4);
    game.finish_richel();
    QVERIFY(game.get_joost().get_health() < 1000);
  }

  /// Tests R3.5: A high kick of Joost takes three times as long as his other strikes, yet is his strongest
  void strikes_differ()
  {
    std::map<Stance, int> durations;
    std::map<Stance, int> strengths;
    for (const auto& strike_key: strike_keys)
    {
      Game game;
      game.start();
      game.press(strike_key.second);
      durations[strike_key.first] = game.get_joost().get_duration();
      // The damage when the complete fist or foot hits
      strengths[strike_key.first] = count_pixels(get_image(game.get_joost().get_picture_name() + "Shadow"), qRgb(255, 0, 0))
        / get_joost_type().strikes.at(strike_key.first).damage_divider;
    }
    for (const Stance stance: { Stance::high_punch, Stance::low_punch, Stance::low_kick })
    {
      QCOMPARE(durations[Stance::high_kick], 3 * durations[stance]);
      QVERIFY(strengths[Stance::high_kick] > strengths[stance]);
    }
  }

  /// Tests R3.6: Richel walks to Joost, looks at him and, when he is near, uses a random punch or kick
  void richel_fights()
  {
    Game game;
    game.start();
    while (game.get_distance() > 100)
    {
      const int distance{game.get_distance()};
      game.move_richel(1);
      game.finish_richel();
      QVERIFY(game.get_distance() < distance);
    }
    std::set<Stance> strikes;
    for (int random_number = 0; random_number != 6; ++random_number)
    {
      game.move_richel(random_number);
      strikes.insert(game.get_richel().get_stance());
      game.finish_richel();
    }
    // Sometimes, Richel does nothing
    QCOMPARE(strikes, std::set<Stance>({ Stance::stand, Stance::low_punch, Stance::high_punch, Stance::low_kick, Stance::high_kick }));
    // When Joost walks behind Richel, Richel turns
    while (game.get_distance() >= 0) game.press_and_finish(Qt::Key_Left);
    game.move_richel(1);
    QCOMPARE(game.get_richel().get_direction(), Direction::left);
    QCOMPARE(game.get_richel().get_stance(), Stance::stand);
    game.move_richel(1);
    QCOMPARE(game.get_richel().get_stance(), Stance::low_punch);
    game.finish_richel();
    while (game.get_distance() <= 0) game.press_and_finish(Qt::Key_Right);
    game.move_richel(1);
    QCOMPARE(game.get_richel().get_direction(), Direction::right);
    QVERIFY(read("qtknokfighterwidget.cpp").contains("move_richel(QRandomGenerator::global()->bounded(6))"));
  }

  /// Tests R3.7: The fight ends when a fighter has no health points left
  void fight_ends_without_health()
  {
    Game game;
    game.start();
    game.approach(20);
    while (game.get_richel().get_health() > 0)
    {
      game.hide_cloud();
      QCOMPARE(game.get_state(), GameState::fight);
      game.press_and_finish(Qt::Key_W);
    }
    // The last cloud is shown first
    QCOMPARE(game.get_state(), GameState::fight);
    game.hide_cloud();
    QCOMPARE(game.get_state(), GameState::game_over);
    // The keys do nothing anymore
    game.press(Qt::Key_W);
    QCOMPARE(game.get_joost().get_stance(), Stance::stand);
  }

  /// Tests R3.8: After a fight, one can start another one
  void another_fight_can_be_started()
  {
    Game game;
    game.start();
    game.approach(20);
    while (game.get_richel().get_health() > 0) game.press_and_finish(Qt::Key_W);
    game.hide_cloud();
    game.get_message()->button(QMessageBox::Ok)->click();
    QCOMPARE(game.get_state(), GameState::start_screen);
    game.start();
    QCOMPARE(game.get_state(), GameState::fight);
    QCOMPARE(game.get_richel().get_health(), 1000);
    QCOMPARE(game.get_health_bar("Richel").value(), 1000);
    QCOMPARE(game.get_distance(), 560);
  }

  /// Tests R4.1: The game starts with a start screen, that shows the keys to use. Any key or a mouse click starts the fight
  void game_starts_with_a_start_screen()
  {
    {
      Game game;
      QCOMPARE(game.get_state(), GameState::start_screen);
      QVERIFY(has_picture(game.get_screenshot(), "Startscherm", QPoint(0, 0)));
      QTest::mouseClick(&game, Qt::LeftButton);
      QCOMPARE(game.get_state(), GameState::fight);
      QVERIFY(!has_picture(game.get_screenshot(), "Startscherm", QPoint(0, 0)));
    }
    for (const Qt::Key key: { Qt::Key_Space, Qt::Key_Left, Qt::Key_Q, Qt::Key_X })
    {
      Game game;
      game.press(key);
      QCOMPARE(game.get_state(), GameState::fight);
      QCOMPARE(game.get_joost().get_stance(), Stance::stand);
    }
    QVERIFY(read("qtknokfighterwidget.cpp").contains("arrow keys to walk, Q and A to punch, W and S to kick"));
  }

  /// Tests R4.2: The start screen shows the version of the game
  void start_screen_shows_the_version()
  {
    QVERIFY(read("qtknokfighterwidget.cpp").contains("\"v\" + get_version()"));
    const QString version{QtKnokfighterWidget::get_version()};
    QVERIFY(read("docs/screenshots.md").contains("## Version " + version));
    QVERIFY(read("debian/changelog").contains("knokfighter (" + version + ")"));
  }

  /// Tests R4.3: The health points of both fighters are shown as bars
  void health_is_shown_as_bars()
  {
    Game game;
    game.start();
    game.approach(20);
    game.press_and_finish(Qt::Key_W);
    game.move_richel(4);
    game.finish_richel();
    QCOMPARE(game.get_health_bar("Joost").maximum(), 1000);
    QCOMPARE(game.get_health_bar("Joost").value(), game.get_joost().get_health());
    QCOMPARE(game.get_health_bar("Richel").value(), game.get_richel().get_health());
    QVERIFY(game.get_joost().get_health() < 1000);
    QVERIFY(game.get_richel().get_health() < 1000);
  }

  /// Tests R4.4: A fighter is shown in the direction he looks at
  void fighters_look_in_their_direction()
  {
    Game game;
    game.start();
    QVERIFY(has_picture(game.get_screenshot(), "RichelStaatRechts", game.get_richel().get_place()));
    QVERIFY(has_picture(game.get_screenshot(), "JoostStaatLinks", game.get_joost().get_place()));
    game.press(Qt::Key_Right);
    QVERIFY(has_picture(game.get_screenshot(), "JoostStaatRechts", game.get_joost().get_place()));
    // All pictures have a direction
    for (const Qt::Key key: { Qt::Key_Q, Qt::Key_A, Qt::Key_W, Qt::Key_S, Qt::Key_Right })
    {
      game.press(key);
      QVERIFY(game.get_joost().get_picture_name().contains("Rechts"));
      while (game.get_joost().get_stance() != Stance::stand) game.end_joost();
      QCOMPARE(game.get_joost().get_picture_name(), "JoostStaatRechts");
    }
  }

  /// Tests R4.5: A little cloud shows where a fighter has been hit
  void cloud_shows_a_hit()
  {
    QtKnokfighterWidget game;
    QTest::keyClick(&game, Qt::Key_Space);
    // A miss
    QTest::keyClick(&game, Qt::Key_S);
    game.end_joost();
    QVERIFY(!game.is_cloud_visible());
    while (game.get_joost().get_place().x() - game.get_richel().get_place().x() > 20)
    {
      QTest::keyClick(&game, Qt::Key_Left);
      while (game.get_joost().get_stance() != Stance::stand) game.end_joost();
    }
    QTest::keyClick(&game, Qt::Key_S);
    game.end_joost();
    QVERIFY(game.is_cloud_visible());
    const QImage with_cloud{game.grab().toImage()};
    game.hide_cloud();
    QVERIFY(game.grab().toImage() != with_cloud);
    QTest::keyClick(&game, Qt::Key_S);
    game.end_joost();
    // There is one cloud at a time
    QTest::keyClick(&game, Qt::Key_S);
    game.end_joost();
    QVERIFY(game.is_cloud_visible());
    // It disappears by itself
    QTRY_VERIFY(!game.is_cloud_visible());
  }

  /// Tests R4.6: Each punch and kick has its own recording, that is played when it starts
  void strikes_have_a_recording()
  {
    Game game;
    game.start();
    game.approach(20);
    std::set<QString> sounds;
    for (const auto& strike_key: strike_keys)
    {
      game.press(strike_key.second);
      QVERIFY(game.get_sound().startsWith("Joost"));
      sounds.insert(game.get_sound());
      while (game.get_joost().get_stance() != Stance::stand) game.end_joost();
    }
    for (int random_number = 1; random_number != 5; ++random_number)
    {
      game.move_richel(random_number);
      QVERIFY(game.get_sound().startsWith("Richel"));
      sounds.insert(game.get_sound());
      game.finish_richel();
    }
    QCOMPARE(sounds.size(), 8U);
    for (const QString& sound: sounds) QVERIFY2(QFile::exists(":/sounds/" + sound + ".wav"), qPrintable(sound));
  }

  /// Tests R4.7: At the end, the game shows who has won
  void game_shows_who_has_won()
  {
    {
      Game game;
      game.start();
      game.approach(20);
      while (game.get_richel().get_health() > 0) game.press_and_finish(Qt::Key_W);
      QVERIFY(!game.get_message());
      game.hide_cloud();
      QCOMPARE(game.get_message()->text(), "Richel is dead! Evil is defeated!");
    }
    {
      Game game;
      game.start();
      game.approach(20);
      while (game.get_joost().get_health() > 0)
      {
        game.move_richel(4);
        game.finish_richel();
      }
      game.hide_cloud();
      QCOMPARE(game.get_message()->text(), "Joost is defeated! All hope for mankind is lost!");
      // Clicking next to the message does not start a new fight
      QTest::mouseClick(&game, Qt::LeftButton);
      QCOMPARE(game.get_state(), GameState::game_over);
    }
  }

  /// Tests R4.8: The website has the storyline of the game
  void website_has_the_storyline()
  {
    QVERIFY(read("docs/README.md").contains("(KnokFighterStory_1_0.pdf)"));
    QVERIFY(read_bytes("docs/KnokFighterStory_1_0.pdf").startsWith("%PDF"));
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/knokfighter>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/knokfighter\""));
  }

  /// Tests R5.2: Written in C++17
  void code_is_cpp17()
  {
    QCOMPARE(__cplusplus / 100, 2017L);
  }

  /// Tests R5.3: The game uses Qt 6
  void game_uses_qt6()
  {
    QCOMPARE(QT_VERSION_MAJOR, 6);
    QVERIFY(read("knokfighter.pro").contains("lessThan(QT_MAJOR_VERSION, 6): error"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: KnokFighter has a 100% code coverage
  void code_coverage_is_complete()
  {
    // No line of the code is excluded from being measured
    QDir folder{QDir::current()};
    while (!folder.exists("docs/requirements.md")) QVERIFY(folder.cdUp());
    for (const QString& filename: folder.entryList({"*.cpp", "*.h"}))
    {
      if (filename.endsWith("_test.cpp")) continue;
      QVERIFY2(!read(filename).contains("_EXCL_"), qPrintable(filename));
      QVERIFY2(!read(".github/workflows/check_build.yaml").contains(filename), qPrintable(filename));
    }
    const QString script{read(".github/workflows/check_build.yaml")};
    for (const QString text: { "--fail-under-line 100", "--fail-under-branch 100", "start_and_close_game.sh" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R5.6: The proof of a requirement that is tested by code is a direct link to its test
  void requirements_link_to_their_test()
  {
    const auto tests = find_requirement_tests();
    for (const requirement& r: read_requirements())
    {
      if (r.status != "Done" || untestable_requirements.count(r.id)) continue;
      const auto test = tests.find(r.id);
      QVERIFY2(test != tests.end(), qPrintable(r.id));
      // If this fails, run 'scripts/update_requirements_proof.py'
      QVERIFY2(r.proof.contains("/blob/main/" + test->second + ")"), qPrintable(r.id));
    }
  }

  /// Tests R6.1: The game is cross-platform: it runs on Linux and Windows
  void game_runs_on_linux_and_windows()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_desktop:"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_windows:"));
  }

  /// Tests R6.2: The Windows version can be downloaded and runs without installing Qt
  void windows_version_is_self_contained()
  {
    QVERIFY(read("docs/README.md").contains("knokfighter_windows.zip"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_wasm:"));
    QVERIFY(read("docs/play.md").contains("<iframe src=\"game/knokfighter.html\""));
  }

  /// Tests R6.4: The game can be played on itch.io
  void game_is_on_itch()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.itch.io/knokfighter"));
  }

  /// Tests R6.5: Every change to the game is uploaded to itch.io automatically
  void game_is_uploaded_to_itch()
  {
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("workflow_run:"));
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("butler push"));
  }

  /// Tests R6.6: The game can be downloaded as a Debian package
  void game_is_a_debian_package()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/knokfighter/knokfighter.deb"));
    QVERIFY(read("debian/control").contains("Package: knokfighter"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: knokfighter_debian"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("qmake6 knokfighter.pro"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("./knokfighter_test"));
  }

  /// Tests R7.2: A CI script checks that the code coverage is 100%
  void ci_checks_coverage()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("Measure code coverage, fail if below 100%"));
  }

  /// Tests R7.3: A CI script checks that the desktop versions start and keep running
  void ci_starts_the_desktop_versions()
  {
    QCOMPARE(read(".github/workflows/build_game.yaml").count("The game must start and keep running"), 2);
  }

  /// Tests R7.4: A CI script checks that the browser version works, by playing it in a browser
  void ci_plays_the_browser_version()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("python scripts/test_play_page.py"));
  }

  /// Tests R7.5: A CI script checks the style of all Markdown files
  void ci_checks_markdown()
  {
    QVERIFY(read(".github/workflows/check_markdown.yaml").contains("markdownlint"));
  }

  /// Tests R7.6: A CI script checks the spelling of all Markdown files
  void ci_checks_spelling()
  {
    QVERIFY(read(".github/workflows/check_spelling.yaml").contains("pyspelling"));
  }

  /// Tests R7.7: A CI script checks for broken links
  void ci_checks_links()
  {
    QVERIFY(read(".github/workflows/check_links.yaml").contains("link-check"));
  }

  /// Tests R7.8: A CI script checks that the Debian package installs, runs and uninstalls
  void ci_checks_the_debian_package()
  {
    const QString script{read(".github/workflows/build_game.yaml")};
    for (const QString text: { "\"debian:13\"", "\"ubuntu:24.04\"", "The package must install",
      "The installed game must run on a screen", "The package must uninstall" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R7.9: The game's code coverage is displayed as a badge in the root `README.md` file
  void readme_shows_code_coverage_badge()
  {
    const QString readme{read("README.md")};
    QVERIFY(readme.contains("codecov.io/gh/richelbilderbeek/"));
    QVERIFY(readme.contains("badge.svg"));
  }

  /// Tests R8.1: There is a Zensical website about the game, that is updated by a CI script
  void website_is_updated_by_ci()
  {
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("zensical build"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("actions/deploy-pages"));
  }

  /// Tests R8.2: The 'Play' page has the game, playable in the browser
  void play_page_has_the_game()
  {
    QVERIFY(read("zensical.toml").contains("\"play.md\""));
    QVERIFY(read("docs/play.md").contains("<iframe"));
  }

  /// Tests R8.3: The 'Devlog' page has the posts of the devlog on itch.io, newest first
  void devlog_is_newest_first()
  {
    const QStringList dates{find_all(read("docs/devlog.md"), R"(^(\d{4}-\d{2}-\d{2})\. )")};
    QVERIFY(!dates.isEmpty());
    QVERIFY(std::is_sorted(dates.rbegin(), dates.rend()));
  }

  /// Tests R8.4: The visitors of each page are counted with GoatCounter, without using cookies
  void visitors_are_counted()
  {
    QVERIFY(read("zensical.toml").contains("javascripts/goatcounter.js"));
    QVERIFY(read("docs/javascripts/goatcounter.js").contains("goatcounter.com"));
  }

  /// Tests R8.5: The 'Screenshots' page shows screenshots of new features in later releases
  void screenshots_page_shows_new_features()
  {
    QVERIFY(read("zensical.toml").contains("{ \"Screenshots\" = \"screenshots.md\" }"));
    const QString page{read("docs/screenshots.md")};
    const QStringList versions{find_all(page, R"(^## (Next version|Version \d+\.\d+)$)")};
    QVERIFY(versions.size() > 1);
    // Each version says what is new and shows it
    for (const QString& section: page.split("\n## ").mid(1))
    {
      QVERIFY2(section.contains("\nNew: "), qPrintable(section));
      const QStringList pictures{find_all(section, R"(!\[[^\]]+\]\(([^)]+)\))")};
      QVERIFY2(!pictures.isEmpty(), qPrintable(section));
      for (const QString& picture: pictures) QVERIFY(!read_bytes("docs/" + picture).isEmpty());
    }
  }

  /// Tests R8.6: The website matches the theme of the game and uses in-game sprites
  void website_uses_in_game_sprites()
  {
    QVERIFY(read("zensical.toml").contains("\"stylesheets/knokfighter.css\""));
    const QString style{read("docs/stylesheets/knokfighter.css")};
    // The green and black of the start screen
    const QImage start_screen{get_image("Startscherm")};
    QVERIFY(count_pixels(start_screen, qRgb(0, 255, 0)) > 1000);
    for (const QString color: { "#00ff00", "#000" }) QVERIFY2(style.contains(color), qPrintable(color));
    for (const QString name: { "RichelStaatRechts", "JoostStaatLinks" })
    {
      QVERIFY2(style.contains("../" + name + ".png"), qPrintable(name));
      // The same picture, with a transparent background
      const QImage sprite{QImage::fromData(read_bytes("docs/" + name + ".png"))};
      const QImage picture{get_image(name)};
      QCOMPARE(sprite.size(), picture.size());
      for (int y = 0; y != picture.height(); ++y)
      {
        for (int x = 0; x != picture.width(); ++x)
        {
          QVERIFY(sprite.pixelColor(x, y).alpha() == 0 || sprite.pixel(x, y) == picture.pixel(x, y));
        }
      }
    }
  }
};

QTEST_MAIN(knokfighter_test)
#include "knokfighter_test.moc"
