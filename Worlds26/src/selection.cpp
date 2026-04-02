#include "selection.hpp"
#include "paths.hpp"
#include "globals.hpp"
#include "pros/screen.hpp"
#include "pros/misc.hpp"
#include "pros/adi.hpp"

void Selection::drawButtons() {
    redButton.draw();
    blueButton.draw();
}

void Selection::initialize() {
    drawButtons();

    while (Globals::color.empty()) {
        pros::delay(20);

        if (redButton.pressed()) {
            Globals::color = "Red";
        } else if (blueButton.pressed()) {
            Globals::color = "Blue";
        }
    }

    // Clear buttons
    pros::screen::set_pen(0x000000);
    pros::screen::fill_rect(redButton.x, redButton.y, redButton.x + redButton.w, redButton.y + redButton.h);
    pros::screen::fill_rect(blueButton.x, blueButton.y, blueButton.x + blueButton.w, blueButton.y + blueButton.h);

    // Show selected color
    pros::screen::set_pen(0xFFFFFF);
    pros::screen::print(TEXT_MEDIUM, 10, 10, ("Selected: " + Globals::color).c_str());
}

void Button::draw() const {
    pros::screen::set_pen(color);
    pros::screen::fill_rect(x, y, x + w, y + h);
    pros::screen::set_pen(0xFFFFFF);
    pros::screen::print(TEXT_MEDIUM, x + 10, y + h / 2 - 5, label.c_str());
}

bool Button::pressed() const {
    auto t = pros::screen::touch_status();
    if (t.press_count > t.release_count) return false;
    return (t.x >= x && t.x <= x + w && t.y >= y && t.y <= y + h);
}