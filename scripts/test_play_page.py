#!/usr/bin/env python3
"""Play the WebAssembly game on the 'Play' page of a built website.

Usage: test_play_page.py <URL of the play page>

The game must show its start screen. After clicking on it, the fight must
start. Joost must walk and kick when pressing the keys, with a sound.
Richel must walk to Joost and hit him, after which Joost has less health.
"""
import sys
import time

import cv2
import numpy
from playwright.sync_api import sync_playwright

TIMEOUT_SECS = 60
# How different an image may be, on average, per pixel and color
MAX_DIFFERENCE = 12
# The places of the pictures of the fighters that stand
JOOST_Y = 250
RICHEL_Y = 225


def read_picture(name):
    return cv2.imread(f"CppKnokfighterResources/{name}.png")


def get_difference(shot, picture):
    """How different is the top-left of the game from this picture?"""
    height, width = picture.shape[:2]
    a = shot[:height, :width].astype(int)
    return numpy.abs(a - picture.astype(int)).mean()


def find_fighter(shot, name, y):
    """Get the x coordinate of a fighter, None if that picture is not there."""
    picture = read_picture(name)
    height, width = picture.shape[:2]
    # The bottom-left pixel has the transparent color
    is_visible = (picture != picture[-1, 0]).any(axis=2)
    best_x = None
    best_difference = MAX_DIFFERENCE
    for x in range(0, 800 - width + 1):
        area = shot[y:y + height, x:x + width]
        if area.shape != picture.shape:
            break
        difference = numpy.abs(area[is_visible].astype(int)
                               - picture[is_visible].astype(int)).mean()
        if difference < best_difference:
            best_x, best_difference = x, difference
    return best_x


def get_health_bar(shot):
    """Get the health bar of Joost."""
    return shot[633:647, 70:794].astype(int)


def main():
    url = sys.argv[1]
    errors = []
    sounds = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch()
        page = browser.new_page(viewport={"width": 1600, "height": 1000})
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.on("console", lambda m: print(f"console: {m.text}"))
        page.on("response", lambda response: sounds.append(
            (response.url, response.status))
            if response.url.endswith(".wav") else None)
        page.goto(url)
        frame = page.locator("iframe")

        def screenshot():
            data = numpy.frombuffer(frame.screenshot(), numpy.uint8)
            return cv2.imdecode(data, cv2.IMREAD_COLOR)

        def wait_for(what, read, is_good):
            print(f"Waiting for {what}")
            deadline = time.time() + TIMEOUT_SECS
            value = read(screenshot())
            while time.time() < deadline and not is_good(value):
                time.sleep(0.1)
                value = read(screenshot())
            if not is_good(value):
                frame.screenshot(path="play_page.png")
            assert is_good(value), f"No {what}, but {value}"
            return value

        def wait_for_picture(what, name, n_rows):
            picture = read_picture(name)[:n_rows]
            wait_for(what, lambda shot: get_difference(shot, picture),
                     lambda difference: difference < MAX_DIFFERENCE)

        wait_for_picture("the start screen", "Startscherm", 400)
        assert not errors, errors
        frame.click()
        wait_for_picture("the arena", "Background", 150)
        full_health = get_health_bar(screenshot())
        wait_for("Joost at the right",
                 lambda shot: find_fighter(shot, "JoostStaatLinks", JOOST_Y),
                 lambda x: x == 580)
        page.keyboard.press("ArrowLeft")
        wait_for("Joost after a step",
                 lambda shot: find_fighter(shot, "JoostStaatLinks", JOOST_Y),
                 lambda x: x == 540)
        page.keyboard.press("w")
        wait_for("a high kick",
                 lambda shot: find_fighter(shot, "JoostSchoptLangzaamLinks",
                                           JOOST_Y - 80),
                 lambda x: x == 540)
        wait_for("Richel walking to Joost",
                 lambda shot: find_fighter(shot, "RichelStaatRechts",
                                           RICHEL_Y),
                 lambda x: x is not None and x > 100)
        wait_for("Joost being hit",
                 lambda shot: numpy.abs(get_health_bar(shot)
                                        - full_health).max(),
                 lambda difference: difference > 40)
        print(f"Sounds: {sounds}")
        assert any("Joostschophoog" in url for url, _ in sounds), sounds
        assert any("Richel" in url for url, _ in sounds), sounds
        assert all(status in (200, 206) for _, status in sounds), sounds
        assert not errors, errors
        browser.close()
    print("OK: the game can be played")


if __name__ == "__main__":
    main()
