#include "selection.hpp"
#include "pros/screen.hpp"
#include "pros/misc.hpp"
#include "main.h"


void Selection::drawButtons() {
    // Black background
    pros::screen::set_pen(0x000000);
    pros::screen::fill_rect(0, 0, 480, 240);

    for (const auto& btn : buttons) {
        btn.draw();
    }
}

void Selection::initialize() {
    // Create 7 buttons (2 rows)
    buttons = {
        {10, 20, 140, 60, "SAWP", 0x444444},
        {170, 20, 140, 60, "L7",   0x444444},
        {330, 20, 140, 60, "R7",   0x444444},

        {10, 95, 140, 60, "L4",   0x444444},
        {170, 95, 140, 60, "R4",  0x444444},
        {330, 95, 140, 60, "L43", 0x444444},
        {10, 170, 140, 60, "R43", 0x444444}
    };

    drawButtons();

    while (selectedAuton.empty()) {
        pros::delay(20);

        for (auto& btn : buttons) {
            if (btn.pressed()) {
                selectedAuton = btn.label;

                // Highlight selected
                btn.color = 0x00FF00;
                drawButtons();

                pros::delay(300); // debounce
                break;
            }
        }
    }

    // Clear screen
    pros::screen::set_pen(0x000000);
    pros::screen::fill_rect(0, 0, 480, 240);

    // Show selection
    pros::screen::set_pen(0xFFFFFF);
    pros::screen::print(pros::E_TEXT_LARGE, 20, 100, ("Selected: " + selectedAuton).c_str());
}

void Button::draw() const {
    pros::screen::set_pen(color);
    pros::screen::fill_rect(x, y, x + w, y + h);

    pros::screen::set_pen(0xFFFFFF);
    pros::screen::print(pros::E_TEXT_MEDIUM, x + 10, y + h / 2 - 8, label.c_str());
}

bool Button::pressed() const {
    auto t = pros::screen::touch_status();

    if (t.touch_status != pros::E_TOUCH_PRESSED) return false;

    return (t.x >= x && t.x <= x + w &&
            t.y >= y && t.y <= y + h);
}