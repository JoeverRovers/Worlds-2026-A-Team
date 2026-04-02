#include <string>
#include "pros/adi.hpp"
#include "pros/misc.hpp"


namespace Robot {
     struct Button {
        int x, y, w, h;
        std::string label;
        uint32_t color;

        void draw() const;
        bool pressed() const;
    };
    class Selection {
        private:
        Button redButton  {20, 100, 200, 100, "Red", 0xFF0000};
        Button blueButton {260, 100, 200, 100, "Blue", 0x0000FF};
        
        public:
        void initialize();
        void drawButtons();
    };
   
}