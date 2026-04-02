#pragma once
#include <string>
#include <vector>
#include <cstdint>

struct Button {
    int x, y, w, h;
    std::string label;
    uint32_t color;

    void draw() const;
    bool pressed() const;
};

class Selection {
private:
    std::vector<Button> buttons;

public:
    std::string selectedAuton = "";

    void initialize();
    void drawButtons();
};