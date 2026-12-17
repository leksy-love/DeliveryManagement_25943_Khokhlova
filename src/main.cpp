#include "ui/main_window.h"

#include <clocale>

/**
 * @brief Start the delivery management application.
 * @return Program exit code.
 */
int main() {
#ifdef _WIN32
    // FLTK 1.4 expects UTF-8 text; use the UTF-8 C runtime locale on Windows.
    std::setlocale(LC_ALL, ".UTF-8");
#else
    std::setlocale(LC_ALL, "");
#endif
    delivery::MainWindow window;
    window.show();
    return Fl::run();
}
