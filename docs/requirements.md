<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of KnokFighter.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L205) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L213) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L222) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L231) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L245) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L258) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L267) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L277) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L292) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L317) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | KnokFighter is a fighting game with photorealistic graphics: a Double Dragon clone | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L343), [2](screenshots/KnokFighter_1_1.png) |
| R2.2 | The goal is to defeat Richel. The player controls Joost, the computer controls Richel | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L349) |
| R2.3 | The game is played with the keyboard: the left and right arrow keys to walk, Q for a high punch, A for a low punch, W for a high kick and S for a low kick | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L368) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](screenshots/KnokFighter_1_1.png) |
| R2.5 | The fighters are the makers of the game: Richèl Bilderbeek and Joost van den Bogaart. They made the photos and the recordings themselves, and both are fine with these being in the game, also in its Windows version and Debian package | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L392) |

## 3. Rules

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | A fight starts with Richel at the left and Joost at the right. They look at each other and have 1000 health points each | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L402) |
| R3.2 | An arrow key lets Joost look in that direction. If he does so already, he takes a step. The fighters cannot leave the arena | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L416) |
| R3.3 | A fighter that walks, punches or kicks, must finish this before doing something else | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L440) |
| R3.4 | A punch or kick hits when, at its end, the fist or foot is on the body of the other. The bigger the part that hits, the more health points the other loses | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L462) |
| R3.5 | The strikes differ: a high kick of Joost takes three times as long as his other strikes, yet is his strongest | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L489) |
| R3.6 | Richel walks to Joost, looks at him and, when he is near, uses a random punch or kick | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L511) |
| R3.7 | The fight ends when a fighter has no health points left | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L546) |
| R3.8 | After a fight, one can start another one | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L567) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The game starts with a start screen, that shows the keys to use. Any key or a mouse click starts the fight | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L584), [2](screenshots/KnokFighter_1_1_start.png) |
| R4.2 | The start screen shows the version of the game | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L605), [2](screenshots/KnokFighter_1_1_start.png) |
| R4.3 | The health points of both fighters are shown as bars | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L614), [2](screenshots/KnokFighter_1_1.png) |
| R4.4 | A fighter is shown in the direction he looks at | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L630) |
| R4.5 | A little cloud shows where a fighter has been hit | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L649), [2](screenshots/KnokFighter_1_1.png) |
| R4.6 | Each punch and kick has its own recording, that is played when it starts | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L679) |
| R4.7 | At the end, the game shows who has won | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L704), [2](screenshots/KnokFighter_1_1_end.png) |
| R4.8 | The [website](#8-website) has the storyline of the game | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L733) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/knokfighter> | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L740) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L746) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L752) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L759) |
| R5.5 | KnokFighter has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L766) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L785) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L799) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L806) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L813) |
| R6.4 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/knokfighter) | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L820) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L826) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L833) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L841) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L848) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L854) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L860) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L866) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L872) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L878) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L884) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L895) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L903) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L910) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L917) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L925) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L932), [2](screenshots/KnokFighter_1_1.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/knokfighter/blob/main/knokfighter_test.cpp#L949), [2](screenshots/website.png) |
| R8.7 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/knokfighter/issues/4) |

<!-- markdownlint-enable MD013 -->
