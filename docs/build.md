# Build

KnokFighter is programmed in C++17 and [Qt 6](https://www.qt.io).

On Debian or Ubuntu:

```bash
sudo apt install build-essential qt6-base-dev qt6-multimedia-dev
qmake6 knokfighter.pro
make
./knokfighter
```

To build and run the tests:

```bash
qmake6 knokfighter_test.pro
make
./knokfighter_test
```

To build the Debian package:

```bash
sudo apt install build-essential debhelper qt6-base-dev qt6-multimedia-dev
dpkg-buildpackage --build=binary --no-sign
```

To work on the game in Qt Creator, open `knokfighter.pro`.

See the workflow `.github/workflows/build_game.yaml`
for how the browser and Windows versions are built.
